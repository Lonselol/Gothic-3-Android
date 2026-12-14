#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace g3 {

// A savegame of the PC game (Community Patch: <name>.g3savcpx header, <name>.g3savcpxdat world; the plain game
// .g3savcp / .g3savcpdat). The data file: "GENOMFLE", u32 size unpacked, u16, u16, a zlib stream. Unpacked: u16 1,
// u32 offset of the string table, the dynamic world (property blocks as in .lrentdat: u16 0x1E, u32 count, then
// u16 name, u16 type (indices into the table), u16 0x1E, u32 size, data), at the offset u8 1, u32 count, the
// strings (u16 length, chars). Read by the port (docs/formats.md, "Zapis gry z PC"): the hero only - his place,
// level, attributes, inventory, worn things, quick slots, and the quests (gCQuestManager_PS).
struct PcSave {
  struct Attrib { std::string tag; int value = 0; int max = -1; };             // gCAttribute / gCStat (max -1: none)
  struct Stack  { std::string guid; int amount = 1, quick = -1, slot = 0; bool learned = false; };  // gCInventoryStack
  struct Quest  { std::string name; int status = 0; int day = 0; float hour = 0; };   // gCQuest_PS Name, gEQuestStatus, ActivationTime_Day/_Hour
  bool     heroFound = false;
  float    m[16] = {};                 // the hero's matrix (translation m[12..14])
  bool     placed = false;
  int      level = 0;                  // gCNPC_PS Level
  std::string lastSpell;               // gCNPC_PS LastSpell
  std::vector<Attrib> attribs;
  std::vector<Stack>  stacks;
  std::vector<std::pair<int,std::string>> slots;   // gCInventorySlot: gESlot, template GUID
  std::vector<Quest>  quests;
  };

// file: the whole .g3savcpxdat (.g3savcpdat). False (and why in log) when it is not one
bool readPcSave(const std::vector<uint8_t>& file, PcSave& out, std::string& log);

}
