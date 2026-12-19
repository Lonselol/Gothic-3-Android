#pragma once
// The choice of a fight motion file by its name (engine-free, so combat_check can test it on a made-up list of names).
// Used by World::fightMoves (src/fight.cpp): one role of the fight (a blow, a parade, a reaction) given as a list of
// name prefixes <actor>_<state>_none_<weapon>_<pose>_<action>_<phase>_n_<side>_, looked up in the archives.
#include <functional>
#include <string>
#include <vector>

namespace combat {

// how the motion of a role was found
enum class MotionPick {
  None,            // no file at all (one weapon)
  OneWeapon,       // the one-weapon file (left hand None)
  Pair,            // (Fix 1165) the file of the pair of one-handers, as named (<actor>_<state>_1H_1H_...)
  PairFwd,         // (Fix 1175) the pair's file of the same name with the side Fwd (sAICombatMoveStart's fallback)
  PairNoBlow,      // (Fix 1175) a blow role the pair has no file for: none (AddMissingAnimation, the command fails)
  PairAgain,       // a pair's name found only in the second pass (its first load failed)
  PairStandIn,     // (Fix 1171) a role that is not a blow: the one-weapon file stands in for the pair's (OURS)
  PairNone,        // the pair: not even a stand-in
  };

struct MotionLookup {
  int         index = -1;      // what load() gave for the file, -1 none
  std::string file;            // the file taken
  MotionPick  pick = MotionPick::None;
  std::string role;            // the first name looked for with the pair (for the log), empty without the pair
  };

// k: the actor's prefix ("hero"); prefixes: the names of the role for one weapon (lower case); left: "none", or the
// UseType word of the left hand ("1h": the pair); findPrefix: the archive names beginning with a prefix; load: the
// index of a file (< 0 not loaded)
MotionLookup lookUpFightMotion(const std::string& k, const std::vector<std::string>& prefixes, const std::string& left,
                               const std::function<std::vector<std::string>(const std::string&)>& findPrefix,
                               const std::function<int(const std::string&)>& load);

}
