/*
 * board.h
 *
 * Per-board support interface. Exactly one src/board/<name>/board.cpp is
 * compiled into each PlatformIO env (see build_src_filter in platformio.ini).
 */

#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

/* Power rails, LEDs, PMU. Called once from setup(). */
void        board_setup();

/* Number of user-visible LEDs board_led() can drive (at least 1). */
uint8_t     board_led_count();

/* Switch LED <index> (0 .. board_led_count()-1) on or off. */
void        board_led(uint8_t index, bool on);

const char *board_name();

#endif /* BOARD_H */
