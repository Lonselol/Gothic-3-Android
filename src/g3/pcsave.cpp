#include "pcsave.h"

#include <cmath>
#include <cstring>

#include "miniz.h"

using namespace g3;

namespace {

struct Prop {
  uint16_t name = 0, type = 0;
  const uint8_t* data = nullptr;
  uint32_t size = 0;
  };

struct Block {
  size_t from = 0, to = 0;
  std::vector<Prop> props;
  };

std::string hexGuid(const uint8_t* p) {
  static const char* hx = "0123456789abcdef";
  std::string g;
  for(int b=0; b<16; ++b) { g += hx[p[b]>>4]; g += hx[p[b]&15]; }
  return g;
  }

bool isMatrix(const float* v) {
  if(std::fabs(v[3])>1e-5f || std::fabs(v[7])>1e-5f || std::fabs(v[11])>1e-5f || std::fabs(v[15]-1.f)>1e-3f)
    return false;
  for(int i=0; i<16; ++i)
    if(!std::isfinite(v[i])) return false;
  for(int r=0; r<3; ++r) {
    const float l = std::sqrt(v[r*4]*v[r*4]+v[r*4+1]*v[r*4+1]+v[r*4+2]*v[r*4+2]);
    if(l<0.9f || l>1.1f) return false;          // a rotation (a person is not scaled)
    }
  return std::fabs(v[12])<1e6f && std::fabs(v[13])<1e6f && std::fabs(v[14])<1e6f &&
         (std::fabs(v[12])>1.f || std::fabs(v[14])>1.f);
  }

// the property blocks of [from, to): u16 0x1E, u32 count (1..499), count properties whose names and types are in the
// table and whose version is 0x1E. A block found, the scan goes on after it (its inner blocks are not visited)
std::vector<Block> scanBlocks(const uint8_t* d, size_t from, size_t to, size_t strings) {
  std::vector<Block> out;
  size_t p = from;
  while(p+6<to) {
    uint16_t tag = 0; uint32_t cnt = 0;
    std::memcpy(&tag,d+p,2);
    std::memcpy(&cnt,d+p+2,4);
    if(tag!=0x1E || cnt==0 || cnt>=500) { ++p; continue; }
    Block b;
    b.from = p;
    size_t q = p+6;
    bool ok = true;
    for(uint32_t i=0; i<cnt; ++i) {
      if(q+10>to) { ok = false; break; }
      Prop pr;
      uint16_t ver = 0;
      std::memcpy(&pr.name,d+q,2);
      std::memcpy(&pr.type,d+q+2,2);
      std::memcpy(&ver,d+q+4,2);
      std::memcpy(&pr.size,d+q+6,4);
      if(pr.name>=strings || pr.type>=strings || ver!=0x1E || q+10+pr.size>to) { ok = false; break; }
      pr.data = d+q+10;
      b.props.push_back(pr);
      q += 10+pr.size;
      }
    if(!ok) { ++p; continue; }
    b.to = q;
    out.push_back(std::move(b));
    p = q;
    }
  return out;
  }

}

bool g3::readPcSave(const std::vector<uint8_t>& file, PcSave& out, std::string& log) {
  out = PcSave{};
  if(file.size()<20 || std::memcmp(file.data(),"GENOMFLE",8)!=0) { log = "not a GENOMFLE file"; return false; }
  uint32_t raw = 0;
  std::memcpy(&raw,file.data()+8,4);
  if(raw<16 || raw>512u*1024u*1024u) { log = "unpacked size " + std::to_string(raw) + " not believable"; return false; }
  std::vector<uint8_t> d(raw);
  mz_ulong len = raw;
  const int zr = mz_uncompress(d.data(),&len,file.data()+16,mz_ulong(file.size()-16));
  if(zr!=MZ_OK || len!=raw) { log = "zlib: " + std::to_string(zr) + ", " + std::to_string(len) + " of " + std::to_string(raw) + " bytes"; return false; }

  // the string table
  uint32_t off = 0;
  std::memcpy(&off,d.data()+2,4);
  if(off+5>d.size()) { log = "no string table"; return false; }
  uint32_t cnt = 0;
  std::memcpy(&cnt,d.data()+off+1,4);
  std::vector<std::string> S;
  S.reserve(cnt);
  size_t p = off+5;
  for(uint32_t i=0; i<cnt; ++i) {
    if(p+2>d.size()) { log = "string table cut"; return false; }
    uint16_t n = 0;
    std::memcpy(&n,d.data()+p,2);
    if(p+2+n>d.size()) { log = "string table cut"; return false; }
    S.emplace_back(reinterpret_cast<const char*>(d.data()+p+2),n);
    p += 2+n;
    }
  auto name = [&](const Prop& pr) -> const std::string& { return S[pr.name]; };
  auto find = [&](const Block& b, const char* n) -> const Prop* {
    for(auto& pr:b.props) if(S[pr.name]==n) return &pr;
    return nullptr;
    };
  auto i32 = [](const Prop* pr) { int32_t v = 0; if(pr && pr->size==4) std::memcpy(&v,pr->data,4); return v; };
  auto en  = [](const Prop* pr) { uint32_t v = 0; if(pr && pr->size==6) std::memcpy(&v,pr->data+2,4); return int(v); };
  auto str = [&](const Prop* pr) { uint16_t v = 0; if(pr && pr->size==2) std::memcpy(&v,pr->data,2); return v<S.size() ? S[v] : std::string(); };
  // eCTemplateEntityProxy: u8 1, u16 0? u8 1 (valid), the GUID
  auto proxy = [](const Prop* pr) { return pr && pr->size>=19 && pr->data[2]==1 ? hexGuid(pr->data+3) : std::string(); };

  const auto blocks = scanBlocks(d.data(),6,off,S.size());

  // the quests: the one block with the property Quests holds them as inner blocks
  for(auto& b:blocks) {
    if(b.props.size()!=1 || name(b.props[0])!="Quests") continue;
    const auto& q = b.props[0];
    const size_t q0 = size_t(q.data-d.data());
    for(auto& qb:scanBlocks(d.data(),q0,q0+q.size,S.size())) {
      const Prop* n = find(qb,"Name");
      const Prop* s = find(qb,"Status");
      if(n==nullptr || s==nullptr) continue;
      PcSave::Quest qu;
      qu.name   = str(n);
      qu.status = en(s);
      // the activation time: long or float as written (its type in the table)
      auto num = [&](const char* nm) -> float {
        const Prop* pr = find(qb,nm);
        if(pr==nullptr || pr->size!=4) return 0.f;
        if(S[pr->type]=="float") { float f = 0; std::memcpy(&f,pr->data,4); return f; }
        return float(i32(pr));
        };
      qu.day  = int(num("ActivationTime_Day"));
      qu.hour = num("ActivationTime_Hour");
      if(!qu.name.empty()) out.quests.push_back(std::move(qu));
      }
    break;
    }

  // the hero: the person whose voice is Player (gCNPC_PS); his inventory, slots and attributes come after it
  size_t hero = blocks.size();
  for(size_t i=0; i<blocks.size(); ++i) {
    const auto& b = blocks[i];
    if(b.props.empty() || name(b.props[0])!="Description") continue;
    if(str(find(b,"Voice"))=="Player") { hero = i; break; }
    }
  if(hero==blocks.size()) { log = std::to_string(blocks.size()) + " blocks, " + std::to_string(S.size()) + " strings, " +
                                  std::to_string(out.quests.size()) + " quests; no person with the voice Player"; return false; }
  out.heroFound = true;
  out.level     = i32(find(blocks[hero],"Level"));
  out.lastSpell = str(find(blocks[hero],"LastSpell"));
  // his place: the last two matrices (world, local) of the entity before his property sets
  {
    const size_t to = blocks[hero].from, from = to>65536 ? to-65536 : 6;
    for(size_t q=to>128 ? to-128 : 0; q>=from && q+128<=to; --q) {
      float a[16], c[16];
      std::memcpy(a,d.data()+q,64);
      std::memcpy(c,d.data()+q+64,64);
      if(isMatrix(a) && isMatrix(c)) { std::memcpy(out.m,a,64); out.placed = true; break; }
      if(q==0) break;
      }
  }
  for(size_t i=hero+1; i<blocks.size() && i<hero+5000; ++i) {
    const auto& b = blocks[i];
    if(b.props.empty()) continue;
    const std::string& first = name(b.props[0]);
    if(first=="TalkedToPlayer" || first=="Description") break;     // his dialog: the end; another person
    if(first=="Amount" && find(b,"Template") && find(b,"QuickSlot")) {
      PcSave::Stack s;
      s.guid    = proxy(find(b,"Template"));
      s.amount  = std::max(1,i32(find(b,"Amount")));
      s.quick   = i32(find(b,"QuickSlot"));
      s.slot    = en(find(b,"Slot"));
      const Prop* l = find(b,"Learned");
      s.learned = l && l->size==1 && l->data[0]!=0;
      if(!s.guid.empty()) out.stacks.push_back(std::move(s));
      }
    else if(first=="Template" && find(b,"Slot")) {
      const std::string g = proxy(find(b,"Template"));
      if(!g.empty()) out.slots.emplace_back(en(find(b,"Slot")),g);
      }
    else if(find(b,"Tag") && find(b,"Value")) {
      PcSave::Attrib a;
      a.tag   = str(find(b,"Tag"));
      a.value = i32(find(b,"Value"))+i32(find(b,"Modifier"));
      if(const Prop* mx = find(b,"BaseMaximum")) a.max = i32(mx)+i32(find(b,"MaximumModifier"));
      if(!a.tag.empty()) out.attribs.push_back(std::move(a));
      }
    }
  log = std::to_string(blocks.size()) + " blocks, " + std::to_string(S.size()) + " strings; hero level " + std::to_string(out.level) +
        ", " + std::to_string(out.stacks.size()) + " stacks, " + std::to_string(out.slots.size()) + " slots, " +
        std::to_string(out.attribs.size()) + " attributes, " + std::to_string(out.quests.size()) + " quests, " +
        (out.placed ? "at " + std::to_string(int(out.m[12])) + "," + std::to_string(int(out.m[13])) + "," + std::to_string(int(out.m[14]))
                    : std::string("no place found"));
  return true;
  }
