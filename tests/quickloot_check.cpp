#include "quickloot.h"
#include <cstdio>

int main() {
  using quickloot::Decision;
  auto expect = [](bool value, const char* message) {
    if(!value) std::fprintf(stderr,"%s\n",message);
    return value;
    };
  bool ok = true;
  ok &= expect(quickloot::decide(999,false,true)==Decision::wait,"holding before 1 s must wait");
  ok &= expect(quickloot::decide(999,true,true)==Decision::open,"short release opens the loot window");
  ok &= expect(quickloot::decide(1000,false,true)==Decision::takeAll,"holding for 1 s takes all");
  ok &= expect(quickloot::decide(1000,true,true)==Decision::takeAll,"release at 1 s takes all even before the next frame");
  ok &= expect(quickloot::decide(1500,true,false)==Decision::cancel,"lost focus or recovered NPC cancels");
  ok &= expect(quickloot::decide(900,true,false)==Decision::cancel,"short release cannot target a different NPC");
  return ok ? 0 : 1;
}
