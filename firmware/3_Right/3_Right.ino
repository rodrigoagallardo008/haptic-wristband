#include <Wire.h>
#include "Adafruit_DRV2605.h"

#define PCAADDR 0x70          // PCA9548 I2C address

// Physical layout:
// 7 = left, 1 = middle, 2 = right
// We'll init all three but ONLY drive channel 2 (right).
const uint8_t motorChannel[3] = {7, 1, 2};

Adafruit_DRV2605 drv;

// Tap pattern parameters
const uint8_t  TAP_EFFECT       = 1;    // DRV2605 built-in "Strong Click"
const uint16_t BETWEEN_TAPS_MS  = 80;   // gap between tap 1 and tap 2
const uint16_t REST_AFTER_MS    = 600;  // rest after the tap-tap pattern

// Select I2C channel on PCA9548A
void pcaselect(uint8_t i) {
  if (i > 7) return;          // only 0-7 valid

  Wire.beginTransmission(PCAADDR);
  Wire.write(1 << i);         // bit mask of channel
  Wire.endTransmission();
}

// Single tap using DRV2605 effect playback
void singleTapEffect(uint8_t ch, uint8_t effect) {
  if (ch > 7) return;

  pcaselect(ch);
  delay(2);

  // Slot 0: the effect we want
  drv.setWaveform(0, effect);
  // Slot 1: 0 marks end of sequence
  drv.setWaveform(1, 0);

  drv.go();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }

  Wire.begin();
  Serial.println("Init PCA9548 + DRV2605L (effect-based tap-tap, right motor)");

  // Init each DRV2605L in INTTRIG mode (effect playback)
  for (uint8_t i = 0; i < 3; i++) {
    uint8_t ch = motorChannel[i];

    pcaselect(ch);
    delay(5);

    Serial.print("Channel ");
    Serial.print(ch);
    Serial.print(": ");

    if (!drv.begin()) {
      Serial.println("DRV2605 NOT found");
    } else {
      Serial.println("DRV2605 OK");
      drv.useERM();                         // ERM motor
      drv.selectLibrary(1);                 // ERM library
      drv.setMode(DRV2605_MODE_INTTRIG);    // internal trigger mode
    }
  }
}

void loop() {
  // Tap-tap pattern on RIGHT motor (channel 2)

  Serial.println("Right motor: tap-tap");

  // First tap
  singleTapEffect(2, TAP_EFFECT);
  delay(BETWEEN_TAPS_MS);

  // Second tap
  singleTapEffect(2, TAP_EFFECT);

  // Rest before repeating
  delay(REST_AFTER_MS);
}
