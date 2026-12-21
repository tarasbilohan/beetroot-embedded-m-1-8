#include <Arduino.h>
#include <Button.h>

#define ADC_PIN 4
#define CONTROLLER_PIN 15

#define PIN_MODE 17

#define BUTTON_MODE 18
#define BUTTON_MANUAL 8

#define THRESHOLD_UP 800
#define THRESHOLD_DOWN 400

unsigned long previousMillis = 0;

const unsigned long ADC_INTERVAL_MS = 500;
const unsigned long DEBOUNCE_DELAY = 50;

bool isControllerOn = false;

Button buttonMode(BUTTON_MODE, DEBOUNCE_DELAY);
Button buttonManual(BUTTON_MANUAL, DEBOUNCE_DELAY);

bool autoMode = true;
bool manualOn = false;

void setup()
{
  // Start the Serial Monitor
  Serial.begin(115200);
  delay(1000);

  pinMode(CONTROLLER_PIN, OUTPUT);

  pinMode(PIN_MODE, OUTPUT);
  digitalWrite(PIN_MODE, LOW);

  buttonMode.begin();
  buttonManual.begin();

  // Set the ADC resolution to 12 bits (0-4095)
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void handleController(uint32_t sensorVoltageMv)
{
  // Voltage drops as it gets darker: turn on below the lower threshold, off above the upper one
  if (!isControllerOn && sensorVoltageMv < THRESHOLD_DOWN)
  {
    isControllerOn = true;
    digitalWrite(CONTROLLER_PIN, HIGH);
  }
  else if (isControllerOn && sensorVoltageMv > THRESHOLD_UP)
  {
    isControllerOn = false;
    digitalWrite(CONTROLLER_PIN, LOW);
  }

  // Serial.printf("Input voltage (mV): %d; Diode state: %s\n", sensorVoltageMv,
  //               isControllerOn ? "ON" : "OFF");
  // Serial.println("");
}

void handleAdc()
{
  const unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= ADC_INTERVAL_MS)
  {
    previousMillis = currentMillis;

    // Read the millivolts
    const uint32_t calibratedVoltageMv = analogReadMilliVolts(ADC_PIN);
    handleController(calibratedVoltageMv);
  }
}

void handleButtonMode()
{
  if (!buttonMode.wasPressed())
  {
    return;
  }

  Serial.println("Button Mode Pressed!");

  autoMode = !autoMode;
  Serial.println(autoMode ? "Auto mode" : "Manual mode");

  digitalWrite(PIN_MODE, autoMode ? LOW : HIGH);

  if (!autoMode)
  {
    manualOn = isControllerOn;
  }
}

void handleButtonManual()
{
  if (!buttonManual.wasPressed())
  {
    return;
  }

  manualOn = !manualOn;
  Serial.println("Button Manual Pressed!");
  Serial.println(manualOn ? "Manual mode ON" : "Manual mode OFF");
}

void loop()
{
  handleButtonMode();

  if (autoMode)
  {
    handleAdc();
  }
  else
  {
    handleButtonManual();

    isControllerOn = manualOn;
    digitalWrite(CONTROLLER_PIN, isControllerOn ? HIGH : LOW);
  }
}
