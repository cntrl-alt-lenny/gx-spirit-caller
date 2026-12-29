#ifndef GAME_OV004_SHIFT_JIS_H_
#define GAME_OV004_SHIFT_JIS_H_

#include "../game/ov004_core.h"

/* Lead bytes 0x81 to 0x9f and 0xe0 to 0xfc. Each row skips trail byte 0x7f. */
enum { SHIFT_JIS_ROW = 188, SHIFT_JIS_LETTERS = 60 * SHIFT_JIS_ROW };
extern const u16 gOv004_ShiftJisLetters[SHIFT_JIS_LETTERS];

#endif
