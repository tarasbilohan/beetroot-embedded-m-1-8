#include <Arduino.h>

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

int buttonModeState = HIGH;
int lastButtonModeReading = HIGH;
unsigned long lastDebounceTimeMode = 0;

int buttonManualState = HIGH;
int lastButtonManualReading = HIGH;
unsigned long lastDebounceTimeManual = 0;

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

  pinMode(BUTTON_MODE, INPUT_PULLUP);
  pinMode(BUTTON_MANUAL, INPUT_PULLUP);

  // Set the ADC resolution to 12 bits (0-4095)
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void handleController(int sensorVoltageMv)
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
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= ADC_INTERVAL_MS)
  {
    previousMillis = currentMillis;

    // Read the millivolts
    int calibratedVoltageMv = analogReadMilliVolts(ADC_PIN);
    handleController(calibratedVoltageMv);
  }
}

void handleButtonMode()
{
  // 1. Зчитуємо поточний стан кнопки
  int reading = digitalRead(BUTTON_MODE);

  // 2. Якщо сигнал змінився — скидаємо таймер
  if (reading != lastButtonModeReading)
  {
    lastDebounceTimeMode = millis();
  }

  // 3. Перевіряємо, чи пройшов час антибрязкоту
  if ((millis() - lastDebounceTimeMode) > DEBOUNCE_DELAY)
  {

    // 4. Якщо стан кнопки стабільний — оновлюємо стан
    if (reading != buttonModeState)
    {
      buttonModeState = reading;

      // 5. Якщо кнопка натиснута (LOW) — збільшуємо лічильник
      if (buttonModeState == LOW)
      {
        Serial.println("Button Mode Pressed!");

        autoMode = !autoMode;
        Serial.println(autoMode ? "Auto mode" : "Manual mode");

        digitalWrite(PIN_MODE, autoMode ? LOW : HIGH);

        if (!autoMode)
        {
          manualOn = isControllerOn;
        }
      }
    }
  }

  // 6. Зберігаємо поточне зчитане
  lastButtonModeReading = reading;
}

void handleButtonManual()
{
  // 1. Зчитуємо поточний стан кнопки
  int reading = digitalRead(BUTTON_MANUAL);

  // 2. Якщо сигнал змінився — скидаємо таймер
  if (reading != lastButtonManualReading)
  {
    lastDebounceTimeManual = millis();
  }

  // 3. Перевіряємо, чи пройшов час антибрязкоту
  if ((millis() - lastDebounceTimeManual) > DEBOUNCE_DELAY)
  {

    // 4. Якщо стан кнопки стабільний — оновлюємо стан
    if (reading != buttonManualState)
    {
      buttonManualState = reading;

      // 5. Якщо кнопка натиснута (LOW) — збільшуємо лічильник
      if (buttonManualState == LOW)
      {
        manualOn = !manualOn;
        Serial.println("Button Manual Pressed!");
        Serial.println(manualOn ? "Manual mode ON" : "Manual mode OFF");
      }
    }
  }

  // 6. Зберігаємо поточне зчитане
  lastButtonManualReading = reading;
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
