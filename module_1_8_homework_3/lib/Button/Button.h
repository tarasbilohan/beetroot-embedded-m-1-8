#pragma once

#include <Arduino.h>

// Debounced push button wired to GND with the internal pull-up (pressed = LOW)
class Button
{
public:
  explicit Button(uint8_t pin, unsigned long debounceDelayMs = 50) noexcept;

  void begin();

  // Call every loop; returns true once per press, after the signal is stable
  bool wasPressed();

private:
  uint8_t pin;
  unsigned long debounceDelayMs;

  int stableState = HIGH;
  int lastReading = HIGH;
  unsigned long lastDebounceTime = 0;
};
