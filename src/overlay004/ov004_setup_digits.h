#ifndef OV004_SETUP_DIGITS_H
#define OV004_SETUP_DIGITS_H

/* The screen on which an address is typed as four groups of three digits. */

#include "ov004_setup_ui.h"

#define DIGITS_COUNT 12

/* What is being typed: the first of the screen's two parameters. */
enum {
    DIGITS_ADDRESS,
    DIGITS_SUBNET_MASK,
    DIGITS_GATEWAY,
    DIGITS_DNS1,
    DIGITS_DNS2,
    DIGITS_PURPOSES
};

typedef struct {
    UiCanvas *canvas;
    UiOam *cursor;
    u8 digits[DIGITS_COUNT];
    u8 position;
    u8 outcome;
} DigitScreen;

extern DigitScreen *data_ov004_02293bbc;

#endif
