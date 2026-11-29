/*
 * board.cpp -- LilyGO T-Echo (nRF52840, SX1262, L76K, 1.54" e-paper)
 *
 * Blue P0.14, green P0.15, red P0.13 -- all active low.
 */

#include <Arduino.h>

#include "../board.h"

static const uint8_t leds[] = { LED_GREEN, LED_RED, LED_BLUE };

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
  return "LilyGO T-Echo";
}
