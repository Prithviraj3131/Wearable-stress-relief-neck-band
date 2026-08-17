#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

/* ---------- PIN CONFIG ---------- */
#define MOTOR_PIN 18

/* ---------- PWM CONFIG ---------- */
#define PWM_FREQ 200
#define PWM_RES  8   // 0–255

/* ---------- FINGER DETECTION ---------- */
#define FINGER_THRESHOLD 35000   // adjusted threshold

MAX30105 particleSensor;

/* ---------- HEART RATE VARIABLES ---------- */
const byte RATE_SIZE = 4;
byte rates[RATE_SIZE];
byte rateSpot = 0;
long lastBeat = 0;

float beatsPerMinute = 0;
int beatAvg = 0;

bool fingerPresent = false;

void setup() {
  Serial.begin(9600);
  Serial.println("Initializing MAX30102...");

  /* ---------- PWM INIT ---------- */
  ledcAttach(MOTOR_PIN, PWM_FREQ, PWM_RES);
  ledcWrite(MOTOR_PIN, 0);

  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 not found. Check wiring!");
    while (1);
  }

  particleSensor.setup();
  particleSensor.setPulseAmplitudeRed(0x1F);   // stronger IR signal
  particleSensor.setPulseAmplitudeGreen(0);

  Serial.println("Place your finger on the sensor");
}

void loop() {
  long irValue = particleSensor.getIR();

  /* ---------- NO FINGER ---------- */
  if (irValue < FINGER_THRESHOLD) {
    if (fingerPresent) {
      Serial.println("Finger removed");
      fingerPresent = false;

      beatsPerMinute = 0;
      beatAvg = 0;
      rateSpot = 0;
      lastBeat = millis();
      for (byte i = 0; i < RATE_SIZE; i++) rates[i] = 0;
    }

    ledcWrite(MOTOR_PIN, 0);   // motor OFF
    delay(200);
    return;
  }

  /* ---------- FINGER JUST PLACED ---------- */
  if (!fingerPresent) {
    Serial.println("Finger detected");
    fingerPresent = true;
    lastBeat = millis();
  }

  /* ---------- HEART BEAT DETECTION ---------- */
  if (checkForBeat(irValue)) {
    long delta = millis() - lastBeat;
    lastBeat = millis();

    beatsPerMinute = 60.0 / (delta / 1000.0);

    if (beatsPerMinute > 20 && beatsPerMinute < 200) {
      rates[rateSpot++] = (byte)beatsPerMinute;
      rateSpot %= RATE_SIZE;

      beatAvg = 0;
      for (byte i = 0; i < RATE_SIZE; i++) {
        beatAvg += rates[i];
      }
      beatAvg /= RATE_SIZE;
    }
  }

  /* ---------- SERIAL OUTPUT ---------- */
  Serial.print("IR=");
  Serial.print(irValue);
  Serial.print(" BPM=");
  Serial.print(beatsPerMinute);
  Serial.print(" Avg BPM=");
  Serial.println(beatAvg);

  /* ---------- VIBRATION LOGIC ---------- */
  // Vibrate ONLY when finger present AND avg BPM > 60
  if (fingerPresent && beatAvg > 75) {
    ledcWrite(MOTOR_PIN, 120);
  } else {
    ledcWrite(MOTOR_PIN, 0);
  }

  delay(20);
}
