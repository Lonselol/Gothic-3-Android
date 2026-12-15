#pragma once
// (Fix 1041, ours) A small pool of worker threads for work that splits into independent pieces (the pose and the
// skinning of each person). run(count, fn) calls fn(i) for every i in [0, count) on the workers and on the calling
// thread, and returns when all are done: one join per call, no lock per piece. With no workers it runs in place.
// Each call has its own batch (counters on the caller's stack); a worker joins a batch under the lock and the
// caller waits until every worker that joined has left it, so no worker can touch a batch after run() returned.

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>
#if defined(__linux__) || defined(__ANDROID__)
#include <unistd.h>
#endif

class JobPool {
  public:
    JobPool() = default;
    ~JobPool() { setWorkers(0); }
    JobPool(const JobPool&) = delete;
    JobPool& operator=(const JobPool&) = delete;

    // how many threads beside the caller (0: everything on the calling thread)
    void setWorkers(int n) {
      if(n==int(threads.size()))
        return;
      {
        std::lock_guard<std::mutex> g(mtx);
        quit = true;
      }
      cv.notify_all();
      for(auto& t:threads) t.join();
      threads.clear();
      {
        std::lock_guard<std::mutex> g(mtx);
        quit = false;
      }
      {
        std::lock_guard<std::mutex> g(mtx);
        tidList.clear();
      }
      for(int i=0; i<n; ++i)
        threads.emplace_back([this]{
#if defined(__linux__) || defined(__ANDROID__)
          { std::lock_guard<std::mutex> g(mtx); tidList.push_back(int(gettid())); }
#endif
          loop();
          });
      }
    int workers() const { return int(threads.size()); }
    // (Fix 1048) the kernel ids of the workers (for the performance hints of Android); may lag just after setWorkers
    std::vector<int> tids() { std::lock_guard<std::mutex> g(mtx); return tidList; }

    void run(size_t count, const std::function<void(size_t)>& fn) {
      if(count==0)
        return;
      if(threads.empty() || count==1) {
        for(size_t i=0; i<count; ++i) fn(i);
        return;
        }
      Batch b;
      b.fn    = &fn;
      b.total = count;
      b.left.store(count);
      {
        std::lock_guard<std::mutex> g(mtx);
        batch = &b;
        ++generation;
      }
      cv.notify_all();
      work(b);                                  // the caller takes pieces too
      std::unique_lock<std::mutex> l(mtx);
      doneCv.wait(l,[&]{ return b.left.load()==0 && b.busy==0; });
      batch = nullptr;
      }

  private:
    struct Batch {
      const std::function<void(size_t)>* fn = nullptr;
      size_t                             total = 0;
      std::atomic<size_t>                next{0}, left{0};
      int                                busy = 0;        // workers inside it (under the lock)
      };

    void work(Batch& b) {
      for(;;) {
        const size_t i = b.next.fetch_add(1);
        if(i>=b.total) return;
        (*b.fn)(i);
        if(b.left.fetch_sub(1)==1) {
          std::lock_guard<std::mutex> g(mtx);
          doneCv.notify_all();
          }
        }
      }
    void loop() {
      uint64_t seen = 0;
      for(;;) {
        Batch* b = nullptr;
        {
          std::unique_lock<std::mutex> l(mtx);
          cv.wait(l,[&]{ return quit || (batch!=nullptr && generation!=seen); });
          if(quit) return;
          seen = generation;
          b = batch;
          ++b->busy;
        }
        work(*b);
        {
          std::lock_guard<std::mutex> g(mtx);
          --b->busy;
          doneCv.notify_all();
        }
        }
      }

    std::vector<std::thread>  threads;
    std::vector<int>          tidList;
    std::mutex                mtx;
    std::condition_variable   cv, doneCv;
    Batch*                    batch = nullptr;
    uint64_t                  generation = 0;
    bool                      quit = false;
  };
