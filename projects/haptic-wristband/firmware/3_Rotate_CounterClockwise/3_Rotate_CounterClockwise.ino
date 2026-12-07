#include <Wire.h>
#include "Adafruit_DRV2605.h"

#define PCAADDR 0x70          // PCA9548 I2C address

// Physical layout:
// 7 = left, 1 = middle, 2 = right
// Counter-clockwise sequence: 2 -> 1 -> 7
const uint8_t motorChannel[3] = {7, 1, 2};  // still used for init

Adafruit_DRV2605 drv;

// Timing + strength (tweak these)
const uint16_t RAMP_STEP_DELAY_MS = 15;   // time between intensity steps
const uint8_t  RAMP_STEP_SIZE     = 20;   // how big each jump in strength is
const uint8_t  MAX_STRENGTH       = 255;  // 0–255, higher = stronger (was 220)

const uint16_t HOLD_PEAK_MS       = 60;   // how long to hold at max (was 60)
const uint16_t SHORT_GAP_MS       = 20;   // between neighbors (2->1, 1->7)
const uint16_t LONG_GAP_MS        = 160;  // between 7->2 (wrap-around)

// Select I2C channel on PCA9548A
void pcaselect(uint8_t i) {
  if (i > 7) return;          // only 0-7 valid

  Wire.beginTransmission(PCAADDR);
  Wire.write(1 << i);         // bit mask of channel
  Wire.endTransmission();
}

// Gradient pulse on one motor: fade in -> hold -> fade out
void gradientBuzz(uint8_t ch) {
  if (ch > 7) return;

  pcaselect(ch);
  delay(2);

  // Ramp up
  for (int v = 0; v <= MAX_STRENGTH; v += RAMP_STEP_SIZE) {
    drv.setRealtimeValue(v);
    delay(RAMP_STEP_DELAY_MS);
  }

  // Hold at peak
  delay(HOLD_PEAK_MS);

  // Ramp down
  for (int v = MAX_STRENGTH; v >= 0; v -= RAMP_STEP_SIZE) {
    drv.setRealtimeValue(v);
    delay(RAMP_STEP_DELAY_MS);
  }

  // Make sure it's fully off
  drv.setRealtimeValue(0);
}

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }

  Wire.begin();
  Serial.println("Init PCA9548 + DRV2605L (REALTIME gradient, 3 motors)");

  // Init each DRV2605L in REALTIME mode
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
      drv.selectLibrary(1);                 // standard ERM library
      drv.setMode(DRV2605_MODE_REALTIME);   // real-time mode
      drv.setRealtimeValue(0);              // start off
    }
  }
}

void loop() {
  // Counter-clockwise: 2 (right) -> 1 (middle) -> 7 (left)

  Serial.println("Gradient on 2 (right)");
  gradientBuzz(2);
  delay(SHORT_GAP_MS);

  Serial.println("Gradient on 1 (middle)");
  gradientBuzz(1);
  delay(SHORT_GAP_MS);

  Serial.println("Gradient on 7 (left)");
  gradientBuzz(7);
  delay(LONG_GAP_MS);   // longer pause before looping back to 2
}
