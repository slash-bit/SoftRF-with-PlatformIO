/*
 * board.cpp -- Seeed SenseCAP Mesh-Tracker X1 (nRF52840, LR2021, Airoha GNSS)
 *
 * Red P0.03, green P0.24, blue P0.28 -- all active high.
 */

#include <Arduino.h>

#include "../board.h"

static const uint8_t leds[] = { PIN_LED2 /* green */, PIN_LED1 /* red */, PIN_LED3 /* blue */ };

void board_setup()
{
  for (uint8_t i = 0; i < sizeof(leds); i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], !LED_STATE_ON);
  }
}

uint8_t board_led_count()
{
  return sizeof(leds);
}

void board_led(uint8_t index, bool on)
{
  digitalWrite(leds[index], on ? LED_STATE_ON : !LED_STATE_ON);
}

const char *board_name()
{
  return "Seeed Mesh-Tracker X1";
}
