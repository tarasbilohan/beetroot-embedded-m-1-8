#include <Arduino.h>

#define ADC_PIN 4
#define VREF 3100
#define ADC_MAX_VALUE 4095
#define CONTROLLER_PIN 15

#define THRESHOLD_UP 800
#define THRESHOLD_DOWN 400

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 500;

int rawToMillivolts(int adcRawData)
{
  return static_cast<int>((static_cast<long>(adcRawData) * VREF) / ADC_MAX_VALUE);
}

void handleController(int sensorVoltageMv)
{
  static bool isControllerOn = false;

  Serial.print("Handle diode\n   ");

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

  Serial.printf("Input voltage (mV): %d; Diode state: %s\n", sensorVoltageMv,
                isControllerOn ? "ON" : "OFF");
}

void setup()
{
  // Start the Serial Monitor
  Serial.begin(115200);
  delay(1000);

  pinMode(CONTROLLER_PIN, OUTPUT);

  // Set the ADC resolution to 12 bits (0-4095)
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop()
{
  const unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    // Read the ADC RAW value
    const int adcRawData = analogRead(ADC_PIN);

    // Convert the RAW value to millivolts
    const int calcVoltageMv = rawToMillivolts(adcRawData);

    // Read the millivolts
    const int calibratedVoltageMv = static_cast<int>(analogReadMilliVolts(ADC_PIN));

    Serial.printf("Debug\n   ");
    Serial.printf("ADC value %d; Millivolts %d; Millivolts %d;\n", adcRawData, calcVoltageMv,
                  calibratedVoltageMv);

    handleController(calibratedVoltageMv);

    Serial.println("");
  }
}