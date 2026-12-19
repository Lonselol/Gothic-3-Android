#pragma once

#include <cmath>
#include <utility>

namespace movement {

inline bool routineSpotOverlaps(float dx, float dy, float dz, float clearance) {
  return std::fabs(dy)<100.f && dx*dx+dz*dz<clearance*clearance;
  }

// Only reject a drop when the current floor is known; distant collision cells may not be loaded yet.
inline bool canStepFromFloor(bool onFloor, bool nextFloor, float feetY, float nextY) {
  return !onFloor || (nextFloor && nextY>=feetY-80.f);
  }

inline bool canFollowGround(float feetY, float groundY) {
  return groundY>=feetY-250.f && groundY<=feetY+120.f;
  }

// Guessed safeguard: only align an unrendered raid participant with a nearby surface at the hero's level.
inline bool canAlignRaidSpawn(float feet, float heroFeet, bool nearBelow, bool foundAbove, float above) {
  return !nearBelow && foundAbove && above>feet+40.f && above<=feet+300.f && above>=heroFeet-120.f &&
         above<=heroFeet+120.f;
  }

inline bool shouldRecoverEmbeddedOrc(bool orc, bool heroVisible, bool alive, bool hasFloor, float heroDistance,
                                     bool hasNearbySurface, float feetY, float surfaceY) {
  const float gap = surfaceY-feetY;
  return orc && heroVisible && alive && !hasFloor && heroDistance<1500.f && hasNearbySurface &&
         gap>40.f && gap<=300.f;
  }

inline std::pair<float,float> embeddedOrcRecoveryOffset(float angle) {
  return {std::sin(angle)*700.f,std::cos(angle)*700.f};
  }

// Approximation (Fix 1218, ours - the game lays the body on its PhysX ragdoll, eCNovodexPhysicsController of
// EMotionFX, against the collision of the world): the support of one particle of the body. The ray looks down from
// 80 cm above the particle (World::ragdoll); a surface found above the particle itself (more than 5 cm) means the
// particle is in or under that thing - kept as it was. A surface under it is its support, also a higher one (a
// step, a table, a barrel the body falls onto) and a lower one up to 250 cm below the last support (a step, a
// ledge it slides off); deeper means a hole in the collision or a cell not loaded yet - kept. Before, a change of
// more than 80 cm either way was refused: a part sliding off a ledge stayed on the old floor and hung in the air,
// a part falling onto a table went into it
inline bool canUpdateRagdollFloor(float previous, float next, float particleY, float scale) {
  return next<=particleY+5.f/scale && next>=previous-250.f/scale;
  }

}
