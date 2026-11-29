/*
 * main.cpp
 *
 * Phase 1: LED blinker. Proves that the toolchain, board definition,
 * linker script (SoftDevice layout) and upload path work for each board.
 * Steps through the board's LEDs and prints a heartbeat on the console.
 */

#include <Arduino.h>

#include "../src/board/board.h"

static const uint32_t BLINK_ON_MS  = 100;
static const uint32_t BLINK_OFF_MS = 900;

static uint8_t  led_index = 0;
static uint32_t beats     = 0;

void setup()
{
  Serial.begin(115200);

  board_setup();

  /* Give USB CDC a moment to enumerate, without blocking a headless board */
  uint32_t start = millis();
  while (!Serial && (millis() - start) < 2000) {
    delay(10);
  }

  Serial.print(F("SoftRF-PIO blinker on "));
  Serial.println(board_name());
}

void loop()
{
  board_led(led_index, true);
  delay(BLINK_ON_MS);
  board_led(led_index, false);
  delay(BLINK_OFF_MS);

  led_index = (led_index + 1) % board_led_count();

  Serial.print(board_name());
  Serial.print(F(" beat "));
  Serial.println(++beats);
}
