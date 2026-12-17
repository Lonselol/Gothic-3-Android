#pragma once

#include <string>
#include <string_view>

// (Fix 1120) The speech synthesizer of the phone for the lines of the talks (android/java/.../Tts.java through JNI), as in
// OpenGothic-Android (NB fix 320, the same author). Not on Android: nothing (speak gives false)
namespace Tts {
  void start();
  bool ready();
  // text in UTF-8; character: a number of the speaker (its pitch), female: a woman's voice, speed: percent 50..200
  bool speak(std::string_view text, int character, bool female, int speed);
  void stop();
  bool speaking();
  // (Fix 1121) where the synthesizer was found, or why not (the log)
  std::string status();
  }
