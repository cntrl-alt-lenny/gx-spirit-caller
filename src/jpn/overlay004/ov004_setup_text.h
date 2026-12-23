#ifndef OV004_SETUP_TEXT_H
#define OV004_SETUP_TEXT_H

/* The screen on which a network name or a key is typed with the keyboard. */

#include "ov004_setup_ui.h"

#define TEXT_MAX 32

/* The first of the screen's two parameters. */
#define TEXT_PURPOSE_NAME 0

typedef struct {
    UiCanvas *canvas;
    UiOam *cursor;
    u8 text[TEXT_MAX + 1];
    u8 length;
    u8 outcome;
} TextScreen;

extern TextScreen *data_ov004_02293958;

/* Whether the text will do: a name must not be empty, a key must have the
 * length of one and be typed in hexadecimal if it is a long one. */
extern BOOL func_ov004_021ede84(void);

#endif
