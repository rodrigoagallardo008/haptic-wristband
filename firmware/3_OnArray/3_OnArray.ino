#include <Wire.h>
#include "Adafruit_DRV2605.h"

#define PCAADDR 0x70          // PCA9548 I2C address
#define MOTOR_COUNT 3         // number of DRV boards

// EDIT THIS based on scanner result!
// Example: if DRVs are on channels 1, 2, 3:
const uint8_t motorChannel[MOTOR_COUNT] = {1, 2, 7};

Adafruit_DRV2605 drv;

// Select I2C channel on PCA9548A
void pcaselect(uint8_t i) {
  if (i > 7) return;          // only 0-7 valid

  Wire.beginTransmission(PCAADDR);
  Wire.write(1 << i);         // bit mask of channel
  Wire.endTransmission();
}

// Play one DRV2605 effect on a specific channel
void playMotor(uint8_t ch, uint8_t effect) {
  if (ch > 7) return;

  pcaselect(ch);              // pick the mux channel
  delay(2);

  drv.setWaveform(0, effect); // effect slot 0
  drv.setWaveform(1, 0);      // end of sequence
  drv.go();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }

  Wire.begin();
  Serial.println("Init PCA9548 + DRV2605L (STAR wiring, 3 motors)");

  // Try to init each motor on its own mux channel
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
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
      drv.selectLibrary(1);              // ERM library
      drv.setMode(DRV2605_MODE_INTTRIG); // internal trigger
    }
  }
}

void loop() {
  // One-by-one through your 3 channels
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
    uint8_t ch = motorChannel[i];

    Serial.print("Buzz on channel ");
    Serial.println(ch);

    playMotor(ch, 1);          // effect #1 = strong click
    delay(300);                // time between motors
  }

  delay(700);                  // pause, then repeat sequence
}
