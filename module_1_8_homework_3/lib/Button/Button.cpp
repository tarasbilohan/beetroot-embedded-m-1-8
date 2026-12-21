#include "Button.h"

Button::Button(uint8_t pin, unsigned long debounceDelayMs) noexcept : pin(pin), debounceDelayMs(debounceDelayMs) {}

void Button::begin()
{
  pinMode(pin, INPUT_PULLUP);
}

bool Button::wasPressed()
{
  const int reading = digitalRead(pin);
  bool pressed = false;

  // Any signal change restarts the debounce timer
  if (reading != lastReading)
  {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelayMs && reading != stableState)
  {
    stableState = reading;
    pressed = stableState == LOW;
  }

  lastReading = reading;

  return pressed;
}
