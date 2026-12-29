#ifndef SPECTRUM_ANALYZER_HPP
#define SPECTRUM_ANALYZER_HPP

#include <stdint.h>

void displaySpectrumAnalyzer(uint8_t brightness_p, uint8_t palette, bool normalizeBands, uint8_t sensitivity_p, uint8_t speed_p, uint16_t rgb, bool showConverterLeds, uint8_t skipStrip);
void setupSpectrumAnalyzer();

// Set the driver brightness to `requestedBrightness` (0-255), lowered as needed to keep the current
// contents of `leds` within the power budget and, if `showConverterLeds`, the diode limit. Call
// before every show. Returns true if the power budget lowered it.
uint8_t getLimitedBrightness(uint8_t requestedBrightness, bool showConverterLeds);

// Logs the estimated power at the requested and at the applied brightness from the last
// getLimitedBrightness. With `showAverage`, also logs the average of the last 30 measurements, and
// does nothing if called again within 2 seconds, so it's safe to call after every show.
void logPowerUsage(bool showAverage = true);
void collectSamples();

// Write mono samples from a Bluetooth A2DP stream into the shared circular buffer.
// stereoData: interleaved L/R int16 pairs at 44100 Hz
// frameCount: number of stereo frames (length in bytes / 4)
void writeBtSamples(const uint8_t* stereoData, uint32_t length);

// Set to true while a Bluetooth audio source is connected.
// When true, displaySpectrumAnalyzer skips the I2S sign-fix and the mic task is suspended.
extern volatile bool bluetoothActive;

// Ask the display task to turn every LED off and show immediately (skipping the shift-down).
// Safe to call from another task; handled at the start of the next displaySpectrumAnalyzer call.
void requestBlankLeds();

#endif
