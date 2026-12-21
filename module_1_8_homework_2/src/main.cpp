#include <Arduino.h>

#define ADC_PIN PA0 // (PA0..PA7, PB0, PB1)
#define VREF 3300
#define ADC_MAX_VALUE 4095.0
#define CONTROLLER_PIN PC13

#define THRESHOLD_UP 800
#define THRESHOLD_DOWN 400

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 500;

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
  Serial.begin(115200);
  delay(1000);

  pinMode(CONTROLLER_PIN, OUTPUT);

  analogReadResolution(12);
}

void loop()
{
  const unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    const int adcRawValue = analogRead(ADC_PIN);
    const int voltageMv = static_cast<int>(adcRawValue * VREF / ADC_MAX_VALUE);

    Serial.printf("Debug\n   ");
    Serial.printf("ADC raw value %d; Millivolts %d;\n", adcRawValue, voltageMv);

    handleController(voltageMv);

    Serial.println("");
  }
}