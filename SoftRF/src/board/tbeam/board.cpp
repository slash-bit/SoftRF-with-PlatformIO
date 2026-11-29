/*
 * board.cpp -- LilyGO T-Beam v1.x (ESP32, SX1276/SX1262, u-blox GNSS)
 *
 * LED 0: the PMU charge LED -- AXP192 on v1.0/v1.1, AXP2101 on v1.2.
 * LED 1: GPIO4, active low (fitted on v1.1 and later).
 */

#include <Arduino.h>
#include <Wire.h>
#include <XPowersLib.h>

#include "../board.h"

#define TBEAM_I2C_SDA     21
#define TBEAM_I2C_SCL     22
#define TBEAM_LED_GPIO    4

static XPowersLibInterface *pmu = nullptr;

void board_setup()
{
  pinMode(TBEAM_LED_GPIO, OUTPUT);
  digitalWrite(TBEAM_LED_GPIO, HIGH);

  XPowersAXP2101 *axp2101 = new XPowersAXP2101(Wire, TBEAM_I2C_SDA, TBEAM_I2C_SCL, AXP2101_SLAVE_ADDRESS);
  if (axp2101->init()) {
    pmu = axp2101;
  } else {
    delete axp2101;
    XPowersAXP192 *axp192 = new XPowersAXP192(Wire, TBEAM_I2C_SDA, TBEAM_I2C_SCL, AXP192_SLAVE_ADDRESS);
    if (axp192->init()) {
      pmu = axp192;
    } else {
      delete axp192;
    }
  }

  if (pmu) {
    pmu->setChargingLedMode(XPOWERS_CHG_LED_OFF);
  }
}

uint8_t board_led_count()
{
  return 2;
}

void board_led(uint8_t index, bool on)
{
  if (index == 0) {
    if (pmu) {
      pmu->setChargingLedMode(on ? XPOWERS_CHG_LED_ON : XPOWERS_CHG_LED_OFF);
    }
  } else {
    digitalWrite(TBEAM_LED_GPIO, on ? LOW : HIGH);
  }
}

const char *board_name()
{
  return "LilyGO T-Beam";
}
