#define _DEBUG_
#define LOG_LEVEL LOG_DEBUG

#include <Arduino.h>
#include <debug.h>

void setup() {
  SERIAL_PORT.begin();

  _PLE("[ERROR] demo error line");
  _PLW("[WARN] demo warning line");
  _PL("[INFO] DebugUtils example started");
  _PLD("[DEBUG] verbose output enabled");
}

void loop() {
  static uint32_t tick = 0;
  _PP("tick=");
  _PL(tick++);
  delay(1000);
}
