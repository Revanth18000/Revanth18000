/*
 * Alcohol Detection & Automatic Engine Locking System
 * Reference implementation: Arduino Uno + analog MQ-3 module.
 *
 * IMPORTANT: Demonstration only. Drive a low-voltage test load, never a
 * real vehicle ignition or fuel system. Calibrate SENSOR_THRESHOLD locally.
 */

const byte SENSOR_PIN = A0;
const byte RELAY_PIN  = 8;
const byte BUZZER_PIN = 9;
const byte LED_PIN    = 13;

// MQ-3 modules differ. Determine a safe threshold from your own sensor.
// This default is only a starting value and must be calibrated.
int SENSOR_THRESHOLD = 450;
const unsigned long WARMUP_MS = 60000UL;
const unsigned long SAMPLE_INTERVAL_MS = 250UL;

unsigned long bootTime;
unsigned long lastSample;
bool alarmActive = false;

void setLockState(bool lockEngine) {
  // Most relay modules are active-LOW. Change this if your module differs.
  digitalWrite(RELAY_PIN, lockEngine ? LOW : HIGH);
  digitalWrite(LED_PIN, lockEngine ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, lockEngine ? HIGH : LOW);
  alarmActive = lockEngine;
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  setLockState(false);

  Serial.begin(9600);
  bootTime = millis();
  Serial.println(F("MQ-3 alcohol detection demo starting"));
  Serial.println(F("Allow sensor warm-up; threshold must be calibrated."));
}

void loop() {
  if (millis() - bootTime < WARMUP_MS) {
    setLockState(false);
    if (millis() - lastSample >= 1000UL) {
      lastSample = millis();
      Serial.println(F("Warming up sensor..."));
    }
    return;
  }

  if (millis() - lastSample < SAMPLE_INTERVAL_MS) return;
  lastSample = millis();

  int sensorValue = analogRead(SENSOR_PIN);
  bool alcoholDetected = sensorValue >= SENSOR_THRESHOLD;
  setLockState(alcoholDetected);

  Serial.print(F("MQ-3 ADC: "));
  Serial.print(sensorValue);
  Serial.print(F(" | threshold: "));
  Serial.print(SENSOR_THRESHOLD);
  Serial.print(F(" | state: "));
  Serial.println(alcoholDetected ? F("ALERT - DEMO LOAD LOCKED")
                                 : F("NORMAL - DEMO LOAD ENABLED"));
}
