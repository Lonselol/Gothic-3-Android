#pragma once
#include <cstdint>

namespace quickloot {
// A press has one target, captured when the action button goes down.
enum class Decision { wait, cancel, open, takeAll };
inline Decision decide(uint64_t elapsedMs, bool released, bool targetAvailable) {
  if(elapsedMs<1000 && !released) return Decision::wait;
  if(!targetAvailable) return Decision::cancel;
  return elapsedMs>=1000 ? Decision::takeAll : Decision::open;
  }
}
