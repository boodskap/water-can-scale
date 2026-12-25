// Four 50 kg half-bridge load cells on an HX711 board. The same for every scale.
#pragma once
#include <Arduino.h>

#include "container_math.h"
#include "sensor_node.h"

constexpr uint8_t PIN_SCALE_DATA = D6;   // HX711 DT
constexpr uint8_t PIN_SCALE_CLOCK = D7;  // HX711 SCK. HIGH puts it to sleep, and the load cells with it.

void prepareLoadCells() {
  pinMode(PIN_SCALE_DATA, INPUT);
  digitalWrite(PIN_SCALE_CLOCK, HIGH);
  pinMode(PIN_SCALE_CLOCK, OUTPUT);
}

bool waitForScale(uint32_t ms) {
  const uint32_t start = millis();
  while (digitalRead(PIN_SCALE_DATA) == HIGH) {
    if (millis() - start > ms) return false;
    delay(2);
  }
  return true;
}

int32_t readScale() {
  uint32_t v = 0;
  noInterrupts();  // a clock pulse over 60 us would put the HX711 to sleep
  for (int i = 0; i < 25; i++) {  // the 25th pulse asks for gain 128 again
    digitalWrite(PIN_SCALE_CLOCK, HIGH);
    delayMicroseconds(1);
    if (i < 24) v = v << 1 | (digitalRead(PIN_SCALE_DATA) == HIGH);
    digitalWrite(PIN_SCALE_CLOCK, LOW);
    delayMicroseconds(1);
  }
  interrupts();
  return static_cast<int32_t>(v << 8) >> 8;  // 24 bits with a sign
}

// Wakes the HX711, weighs until the readings agree, and lets it sleep again.
bool weigh(int32_t& counts) {
  bool good = false;
  digitalWrite(PIN_SCALE_CLOCK, LOW);
  for (int attempt = 0; attempt < 3 && !good; attempt++) {
    int32_t values[8];
    size_t count = 0;
    // The first ones after waking up are not settled yet.
    for (int i = 0; i < 12 && waitForScale(700); i++) {
      const int32_t v = readScale();
      if (i >= 4) values[count++] = v;
    }
    if (count < 8) {
      LOG("The HX711 does not answer\n");
      break;
    }
    good = container::steadyValue(values, count, counts);
  }
  digitalWrite(PIN_SCALE_CLOCK, HIGH);
  return good;
}
