#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <unordered_map>
#include <vector>

// Fix 1222-1223: the flee points of the navigation map and gCNavigationMap::GetNearestFleePoint (Game.dll 0x10123120).
//
// The game: every gCInteraction_PS of a world entity registers itself with the navigation map when its property set
// is added (gCInteraction_PS::OnPropertySetAdded 0x101b12d0 -> gCNavigationMap::RegisterInteractionPS 0x10122fd0, the
// list +0x98; templates are left out), whatever file of the world it comes from. CompileStaticNavigationScene
// (0x101294d0) gives each of them its navigation zone (GetZone of its position -> +0xb8) and copies those of UseType
// 0x73 (115) into the list of flee points (+0xa4). GetNearestFleePoint(self, attacker, out, minDist):
//  - self stands in no zone (GetZone) -> none;
//  - the net index of self's zone (gCNavZone_PS +0x100 / gCNavPath_PS +0xc8) must equal that of the point's zone;
//  - d = |self - point|^2 in 2D (GetSquareMagnitude2D) must be >= minDist^2 and < the best "behind" point so far;
//  - with an attacker: d < |attacker - point|^2 (2D), then dot(self - attacker, point - attacker) (y = 0) > 0 is
//    "behind" (the nearest of those wins), else it is a candidate of the rest (the nearest of those, taken only when
//    no "behind" point was found).
// The result does not depend on the order of the list: the nearest "behind" point, else the nearest of the rest.
// FleePointIndex keeps the points on a grid (ours, the game walks its whole list) and searches it ring by ring.
namespace g3 {

struct FleePointIndex {
  struct Point { float x = 0, y = 0, z = 0; int net = -1; };   // net < 0: the point has no zone (never taken)
  struct Result { int index = -1; bool behind = false; float dist2 = 0; int looked = 0; };

  float cell = 4000.f;                                       // cm; a grid cell (ours)
  std::vector<Point> pts;

  void clear() { pts.clear(); grid.clear(); minCx = minCz = 0; maxCx = maxCz = -1; }
  void add(const Point& p) { pts.push_back(p); }
  void build() {
    grid.clear();
    minCx = minCz = std::numeric_limits<int>::max(); maxCx = maxCz = std::numeric_limits<int>::min();
    for(size_t i=0; i<pts.size(); ++i) {
      const int cx = cellOf(pts[i].x), cz = cellOf(pts[i].z);
      grid[key(cx,cz)].push_back(int(i));
      minCx = std::min(minCx,cx); maxCx = std::max(maxCx,cx); minCz = std::min(minCz,cz); maxCz = std::max(maxCz,cz);
      }
    if(pts.empty()) { minCx = minCz = 0; maxCx = maxCz = -1; }
    }

  // GetNearestFleePoint: self (sx,sz) in the net selfNet (< 0: self in no zone -> none), the attacker (ax,az) when
  // hasAttacker, minDist (Entity::GetNearestFleePoint of ZS_Flee's 0x100086e0: 1000 cm, DAT_100fcf48)
  Result nearest(float sx, float sz, int selfNet, bool hasAttacker, float ax, float az, float minDist,
                 std::span<const int> blocked = {}, float maxDist = std::numeric_limits<float>::infinity()) const {
    Result r;
    if(selfNet<0 || pts.empty()) return r;
    const float min2 = minDist*minDist;
    float bestBehind = maxDist*maxDist, bestOther = bestBehind;
    int behind = -1, other = -1;
    auto test = [&](int i) {
      const Point& p = pts[size_t(i)];
      ++r.looked;
      if(p.net!=selfNet || std::find(blocked.begin(),blocked.end(),i)!=blocked.end()) return;
      const float dx = sx-p.x, dz = sz-p.z, d = dx*dx+dz*dz;
      if(d<min2 || !(d<bestBehind)) return;
      if(!hasAttacker) { bestBehind = d; behind = i; return; }
      const float bx = ax-p.x, bz = az-p.z;
      if(!(d<bx*bx+bz*bz)) return;                                    // nearer the attacker than self
      const float ux = sx-ax, uz = sz-az, vx = p.x-ax, vz = p.z-az;
      if(ux*vx+uz*vz>0.f) { bestBehind = d; behind = i; }
      else if(d<bestOther) { bestOther = d; other = i; }
      };
    // rings of cells round self: ring k holds the points at least (k-1)*cell away; once a "behind" point is nearer
    // than that, no farther ring can hold a nearer one. Without one every cell is looked at (the rest wins)
    const int cx = cellOf(sx), cz = cellOf(sz);
    const int rings = std::max({cx-minCx,maxCx-cx,cz-minCz,maxCz-cz,0});
    for(int k=0; k<=rings; ++k) {
      if(behind>=0) {
        const float near = float(k-1)*cell;
        if(near>0.f && near*near>bestBehind) break;
        }
      for(int x=cx-k; x<=cx+k; ++x)
        for(int z=cz-k; z<=cz+k; ++z) {
          if(std::abs(x-cx)!=k && std::abs(z-cz)!=k) continue;        // the edge of the ring only
          auto it = grid.find(key(x,z));
          if(it==grid.end()) continue;
          for(int i:it->second) test(i);
          }
      }
    if(behind>=0) { r.index = behind; r.behind = true; r.dist2 = bestBehind; }
    else if(other>=0) { r.index = other; r.behind = false; r.dist2 = bestOther; }
    return r;
    }

  // the same by walking the whole list as the game does (for the checks)
  Result nearestLinear(float sx, float sz, int selfNet, bool hasAttacker, float ax, float az, float minDist) const {
    Result r;
    if(selfNet<0) return r;
    const float min2 = minDist*minDist;
    float best = std::numeric_limits<float>::infinity(), bestRest = best;
    int pick = -1, rest = -1;
    for(size_t i=0; i<pts.size(); ++i) {
      const Point& p = pts[i];
      ++r.looked;
      if(p.net!=selfNet) continue;
      const float dx = sx-p.x, dz = sz-p.z, d = dx*dx+dz*dz;
      if(!(min2<=d && d<best)) continue;
      if(!hasAttacker) { best = d; pick = int(i); continue; }
      const float bx = ax-p.x, bz = az-p.z;
      if(!(d<bx*bx+bz*bz)) continue;
      const float ux = sx-ax, uz = sz-az, vx = p.x-ax, vz = p.z-az;
      if(ux*vx+uz*vz<=0.f) { if(d<bestRest) { bestRest = d; rest = int(i); } }
      else { best = d; pick = int(i); }
      }
    if(pick>=0) { r.index = pick; r.behind = true; r.dist2 = best; }
    else if(rest>=0) { r.index = rest; r.dist2 = bestRest; }
    return r;
    }

  private:
    std::unordered_map<int64_t,std::vector<int>> grid;
    int minCx = 0, minCz = 0, maxCx = -1, maxCz = -1;
    int cellOf(float v) const { return int(std::floor(v/cell)); }
    static int64_t key(int x, int z) { return (int64_t(x)<<32) ^ int64_t(uint32_t(z)); }
  };

// Fix 1224: the speed of a movement mode (gCCharacterMovement_PS::SetSpeedByMode, Game.dll 0x100e9390): the modifier
// of the mode times ForwardSpeedMax of the template. _AI_Goto_Ext's walk mode 0..3 -> movement mode 2..5 (sneak,
// walk SlowModifier, run 1, sprint FastModifier). fwd / fast <= 0: not in the template.
inline float gotoSpeed(int walkMode, float fwdSpeedMax, float slowMod, float fastMod, float fwdFallback, float fastFallback) {
  const float fwd = fwdSpeedMax>0.f ? fwdSpeedMax : fwdFallback;
  if(walkMode==3) return fwd*(fastMod>0.f ? fastMod : fastFallback);
  if(walkMode==1) return fwd*(slowMod>0.f ? slowMod : 0.375f);   // 0.375: SlowModifier of the hero's template (log)
  return fwd;
  }

}
