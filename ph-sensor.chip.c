#include "wokwi-api.h"
#include <math.h>

typedef struct {
  float t;
  pin_t a0;
} chip_state_t;

chip_state_t chip;

void sleep_ms(int ms) {
  volatile int count = ms * 8000;
  while (count--) {
    __asm__("nop");
  }
}

void chip_init() {
  chip.t = 0;
  chip.a0 = pin_init("A0", ANALOG);
}

void chip_loop() {
  chip.t += 0.05;
  float voltage = 2.5 + 0.5 * sinf(chip.t);
  pin_write(chip.a0, voltage);
  sleep_ms(100);  // Delay manual 100ms
}
