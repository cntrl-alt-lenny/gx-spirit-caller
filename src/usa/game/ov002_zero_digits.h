/* The zeros that the digits of the results start from. */
#ifndef GAME_OV002_ZERO_DIGITS_H_
#define GAME_OV002_ZERO_DIGITS_H_

#include "game/ov002_result_digit.h"

typedef struct {
    Ov002ResultDigit row;           /* for the amounts in the rows */
    Ov002ResultDigit sprite;        /* for the digits drawn as sprites */
    int unk8[5];                    /* no code refers to these by address */
} Ov002ResultZeroDigits;            /* 28 bytes */
extern const Ov002ResultZeroDigits gOv002_ResultZeroDigits;

#endif
