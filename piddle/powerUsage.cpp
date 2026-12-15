#include "powerUsage.hpp"

// Measured on a 150 LED AliExpress WS2815 SMD5050 strip at 12V:
//   idle (all off):        0.394 A
//   full brightness white: ~1.585 A, linear in max(r, g, b) in between
static constexpr float IDLE_AMPS_PER_LED = 0.394f / 150.0f;
static constexpr float AMPS_PER_LED_PER_LEVEL = (1.585f - 0.394f) / 150.0f / 255.0f;
// One factor of 255 comes from the channel value, the other from the brightness scale
static constexpr float AMPS_PER_LED_PER_LEVEL_PER_BRIGHTNESS = AMPS_PER_LED_PER_LEVEL / 255.0f;

static uint32_t sumOfMaxChannels(const CRGB* leds, const size_t count) {
  // 255 * count fits comfortably in 32 bits
  uint32_t sum = 0;
  for (size_t i = 0; i < count; ++i) {
    const CRGB& led = leds[i];
    sum += max(led.r, max(led.g, led.b));
  }
  return sum;
}

float estimateAmps12V(const CRGB* leds, const size_t count, const uint8_t brightness) {
  // Multiplying by brightness gives at most 255 * 255 * count, which fits in 32 bits for up to
  // ~66k LEDs.
  const uint32_t scaled = sumOfMaxChannels(leds, count) * brightness;
  return count * IDLE_AMPS_PER_LED + scaled * AMPS_PER_LED_PER_LEVEL_PER_BRIGHTNESS;
}

uint8_t maxBrightnessForAmps12V(
  const CRGB* leds,
  const size_t count,
  const uint8_t requestedBrightness,
  const float maxAmps
) {
  // amps = idle + sum * brightness * k is linear in brightness, so solve for it directly
  const float headroom = maxAmps - count * IDLE_AMPS_PER_LED;
  if (headroom <= 0.0f) {
    return 0;
  }
  const uint32_t sum = sumOfMaxChannels(leds, count);
  if (sum == 0) {
    return requestedBrightness;
  }
  const float limit = headroom / (sum * AMPS_PER_LED_PER_LEVEL_PER_BRIGHTNESS);
  if (limit >= requestedBrightness) {
    return requestedBrightness;
  }
  return static_cast<uint8_t>(limit); // Truncate so we stay at or under the limit
}
