#ifndef OV004_SETUP_NUMPAD_H
#define OV004_SETUP_NUMPAD_H

/* The number pad on the touch screen: ten digits, two function keys and two
 * buttons. It slides in and out from below, row by row. */

#include "ov004_setup_ui.h"

#define NUMPAD_DIGITS 10
#define NUMPAD_FUNCTION_KEYS 2
#define NUMPAD_BUTTONS 2
#define NUMPAD_ROWS 4
#define NUMPAD_COLUMNS 3
#define NUMPAD_BUTTON_ROW NUMPAD_ROWS
#define NUMPAD_SLIDE_STEP 12        /* pixels a row moves per frame */

typedef struct {
    UiCanvas *canvases[NUMPAD_ROWS];
    UiOam *digits[NUMPAD_DIGITS];
    UiOam *functionKeys[NUMPAD_FUNCTION_KEYS];
    UiSprite *buttons[NUMPAD_BUTTONS];
    UiSprite *rows[NUMPAD_ROWS];
    UiSprite *cursor;
    UiTask *task;
    u8 typed;
    s8 touchedKey;
    s8 litKey;
    s8 selectedKey;
    s8 previousKey;
    u8 heldFrames;
    u8 canDelete;
    u8 canType;
    u8 canConfirm;
    u8 refused;
} NumberPad;

extern NumberPad *data_ov004_02293b20;

/* Corners of the digits: three in each row, one in the last. */
extern const UiPoint data_ov004_02209350[NUMPAD_DIGITS];

/* Moves a row to `y`: 0 to 3 the digits', 4 the two buttons'. */
extern void func_ov004_021e6508(int row, int y);

/* Tasks that slide the rows in, first row first, and out, last row first. */
extern void func_ov004_021e6fe8(UiTask *task, void *arg);
extern void func_ov004_021e7084(UiTask *task, void *arg);
extern void func_ov004_021e7120(UiTask *task, void *arg);
extern void func_ov004_021e606c(UiTask *task, void *arg);
extern void func_ov004_021e60e4(UiTask *task, void *arg);

#endif
