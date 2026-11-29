/*
 * board.cpp -- Seeed SenseCAP T1000-E (nRF52840, LR1110, AG3335)
 *
 * Power rails are switched on by initVariant() in variants/tracker-t1000-e.
 * One green LED on P0.24, active high.
 */

#include <Arduino.h>

#include "../board.h"

void board_setup()
{
  pinMode(PIN_LED1, OUTPUT);
  digitalWrite(PIN_LED1, !LED_STATE_ON);
}

uint8_t board_led_count()
{
  return 1;
}

void board_led(uint8_t index, bool on)
{
  (void) index;
  digitalWrite(PIN_LED1, on ? LED_STATE_ON : !LED_STATE_ON);
}

const char *board_name()
{
  return "Seeed T1000-E";
}
