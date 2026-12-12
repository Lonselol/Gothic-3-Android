#include "g3/effects.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
template<class T>
void append(std::vector<uint8_t>& out, T value) {
  const auto* p = reinterpret_cast<const uint8_t*>(&value);
  out.insert(out.end(),p,p+sizeof(value));
  }

void property(std::vector<uint8_t>& out, uint16_t name, uint16_t type, const std::vector<uint8_t>& value) {
  append(out,name);
  append(out,type);
  append(out,uint16_t(0x1e));
  append(out,uint32_t(value.size()));
  out.insert(out.end(),value.begin(),value.end());
  }

std::vector<uint8_t> enumValue(uint32_t value) {
  std::vector<uint8_t> out;
  append(out,uint16_t(1));
  append(out,value);
  return out;
  }

void command(std::vector<uint8_t>& out, uint16_t cls, const std::vector<uint8_t>& block) {
  static const uint8_t head[6] = {1,0,1,1,0,1};
  static const uint8_t mid[7] = {1,0,0,0x53,0,0x53,0};
  out.insert(out.end(),head,head+6);
  append(out,cls);
  out.insert(out.end(),mid,mid+7);
  append(out,uint32_t(block.size()));
  out.insert(out.end(),block.begin(),block.end());
  }

std::vector<uint8_t> f32(float value) {
  std::vector<uint8_t> out;
  append(out,value);
  return out;
  }

bool near(float a, float b) { return std::fabs(a-b)<0.001f; }
}

int main() {
  const std::vector<std::string> strings = {
    "", "test", "gCEffectCommandPlaySound", "gCEffectCommandPlayVoice", "gCEffectCommandMusicTrigger",
    "TimeOffset", "float", "Volume", "MinDistance", "MaxDistance", "Sample", "bCString",
    "Location", "Situation", "DayTime", "Variation", "Transition", "TransitionMode", "gEMusicTransition",
    "Exit", "gEMusicTriggerTime", "Entrance", "gEMusicFragmentPosition", "ConnectIn", "int", "ConnectOut",
    "IsStopTrigger", "bool", "WaitForBegin", "test_sound.wav", "harbor", "explore", "Day", "night",
    "MatchingConnector", "NextExit", "RandomEntrance", "crossfade"
    };
  auto sid = [&](const char* name) {
    for(size_t i=0; i<strings.size(); ++i)
      if(strings[i]==name) return uint16_t(i);
    return uint16_t(0);
    };

  std::vector<uint8_t> soundProps;
  append(soundProps,uint16_t(0x1e)); append(soundProps,uint32_t(4));
  property(soundProps,sid("Volume"),sid("float"),f32(0.7f));
  property(soundProps,sid("MinDistance"),sid("float"),f32(120.f));
  property(soundProps,sid("MaxDistance"),sid("float"),f32(2400.f));
  property(soundProps,sid("TimeOffset"),sid("float"),f32(1.25f));
  append(soundProps,uint16_t(1)); append(soundProps,uint32_t(1));
  append(soundProps,sid("test_sound.wav")); append(soundProps,1.f);

  std::vector<uint8_t> voiceProps;
  append(voiceProps,uint16_t(0x1e)); append(voiceProps,uint32_t(2));
  std::vector<uint8_t> voiceSample;
  append(voiceSample,sid("test_sound.wav"));
  property(voiceProps,sid("Sample"),sid("bCString"),voiceSample);
  std::vector<uint8_t> voiceTime;
  append(voiceTime,0.5f);
  property(voiceProps,sid("TimeOffset"),sid("float"),voiceTime);

  std::vector<uint8_t> musicProps;
  append(musicProps,uint16_t(0x1e)); append(musicProps,uint32_t(7));
  std::vector<uint8_t> strValue;
  append(strValue,sid("harbor")); property(musicProps,sid("Location"),sid("bCString"),strValue);
  strValue.clear(); append(strValue,sid("explore")); property(musicProps,sid("Situation"),sid("bCString"),strValue);
  strValue.clear(); append(strValue,sid("night")); property(musicProps,sid("DayTime"),sid("bCString"),strValue);
  strValue.clear(); append(strValue,sid("crossfade")); property(musicProps,sid("Transition"),sid("bCString"),strValue);
  property(musicProps,sid("TransitionMode"),sid("gEMusicTransition"),enumValue(2));
  property(musicProps,sid("Exit"),sid("gEMusicTriggerTime"),enumValue(3));
  property(musicProps,sid("Entrance"),sid("gEMusicFragmentPosition"),enumValue(2));
  const std::vector<uint8_t> timedMusic = f32(2.f);
  const uint32_t musicPropCount = 8;
  std::memcpy(musicProps.data()+2,&musicPropCount,4);
  property(musicProps,sid("TimeOffset"),sid("float"),timedMusic);

  std::vector<uint8_t> data(14);
  std::memcpy(data.data(),"GENOMFLE",8);
  const uint16_t version = 1;
  std::memcpy(data.data()+8,&version,2);
  append(data,uint16_t(1)); append(data,uint32_t(1));
  append(data,sid("test")); append(data,uint16_t(1)); append(data,uint32_t(3));
  command(data,sid("gCEffectCommandPlaySound"),soundProps);
  command(data,sid("gCEffectCommandPlayVoice"),voiceProps);
  command(data,sid("gCEffectCommandMusicTrigger"),musicProps);
  const uint32_t tableOffset = uint32_t(data.size());
  std::memcpy(data.data()+10,&tableOffset,4);
  append(data,uint32_t(0xdeadbeef)); append(data,uint8_t(1)); append(data,uint32_t(strings.size()));
  for(const auto& s:strings) { append(data,uint16_t(s.size())); data.insert(data.end(),s.begin(),s.end()); }

  std::unordered_map<std::string,g3::Effect> effects;
  std::string log;
  const bool loaded = g3::loadEffectMap(data,effects,log);
  const auto it = effects.find("test");
  const bool has = it!=effects.end();
  const bool ok = loaded && has && it->second.sounds.size()==1 && it->second.voices.size()==1 &&
      it->second.musicTriggers.size()==1 && it->second.sounds[0].files.size()==1 &&
      it->second.sounds[0].files[0].first=="test_sound.wav" && near(it->second.sounds[0].volume,0.7f) &&
      near(it->second.sounds[0].timeOffset,1.25f) && it->second.voices[0].sample=="test_sound.wav" &&
      near(it->second.voices[0].timeOffset,0.5f) && it->second.musicTriggers[0].location=="harbor" &&
      it->second.musicTriggers[0].situation=="explore" && it->second.musicTriggers[0].transition=="crossfade" &&
      it->second.musicTriggers[0].mode==2 && it->second.musicTriggers[0].time==3 &&
      it->second.musicTriggers[0].position==2 && near(it->second.musicTriggers[0].timeOffset,2.f);
  std::printf("%s effect sound, voice, music trigger and TimeOffset properties\n",ok ? "[ok]  " : "[FAIL]");
  if(!ok) std::printf("parser: %s\n",log.c_str());
  return ok ? 0 : 1;
  }
