// Wokwi Custom Chip - For docs and examples see:
// https://docs.wokwi.com/chips-api/getting-started
//
// SPDX-License-Identifier: MIT
// Copyright 2023 D4JTD_Naufal Muhammad dzaka

#include "wokwi-api.h"
#include <math.h>

pin_t pinA0;

void setup() {
  pinA0 = pin_init("A0", ANALOG);
}

void loop() {
  static float t = 0;
  float volt = 2.0 + 1.0 * sinf(t);  // naik-turun antara 1V–3V
  pin_write(pinA0, volt);
  t += 0.05;

  // delay simulasi
  for (volatile int i = 0; i < 50000; i++) { }
}
