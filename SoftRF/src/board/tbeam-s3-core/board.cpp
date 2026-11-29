/*
 * board.cpp -- LilyGO T-Beam Supreme / T-Beam S3 Core (ESP32-S3, SX1262, AXP2101)
 *
 * No MCU-driven LED; the AXP2101 charge LED (PMU on I2C GPIO42/41) is blinked.
 */

#include <Arduino.h>
#include <Wire.h>
#include <XPowersLib.h>

#include "../board.h"

#define TBEAM_S3_PMU_SDA  42
#define TBEAM_S3_PMU_SCL  41

static XPowersAXP2101 pmu(Wire, TBEAM_S3_PMU_SDA, TBEAM_S3_PMU_SCL, AXP2101_SLAVE_ADDRESS);
static bool pmu_ok = false;

void board_setup()
{
  pmu_ok = pmu.init();
  if (pmu_ok) {
    pmu.setChargingLedMode(XPOWERS_CHG_LED_OFF);
  }
}

uint8_t board_led_count()
{
  return 1;
}

void board_led(uint8_t index, bool on)
{
  (void) index;
  if (pmu_ok) {
    pmu.setChargingLedMode(on ? XPOWERS_CHG_LED_ON : XPOWERS_CHG_LED_OFF);
  }
}

const char *board_name()
{
  return "LilyGO T-Beam S3 Core";
}
