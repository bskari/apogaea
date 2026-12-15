#ifndef POWER_USAGE_HPP
#define POWER_USAGE_HPP

#include <FastLED.h>
#include <stddef.h>
#include <stdint.h>

// Estimate the current draw, in amps at 12V, of WS2815 strips showing `leds` at the given driver
// brightness (0-255). `leds` must hold the final output values (after gamma correction).
//
// Measured model (see content/blog/led-power/readings.csv): each LED draws a constant idle current
// plus an amount proportional to its brightest channel. The other channels are free.
float estimateAmps12V(const CRGB* leds, size_t count, uint8_t brightness);

// Highest brightness (at most `requestedBrightness`) at which the estimated draw stays at or under
// `maxAmps`. Returns 0 if the idle draw alone exceeds `maxAmps`.
uint8_t maxBrightnessForAmps12V(
  const CRGB* leds,
  size_t count,
  uint8_t requestedBrightness,
  float maxAmps
);

#endif
