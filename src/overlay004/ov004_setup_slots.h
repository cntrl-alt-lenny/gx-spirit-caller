#ifndef OV004_SETUP_SLOTS_H
#define OV004_SETUP_SLOTS_H

/* The screen that lists the three stored connections, each with a button that
 * erases it. */

#include "ov004_setup_ui.h"

#define SLOT_COUNT 3

/* What the cursor stands on: a connection, the button between the rows, or
 * a connection's erase button. */
enum {
    SLOT_CURSOR_BOTTOM = 3,
    SLOT_CURSOR_ERASE = 4
};

typedef struct {
    void *background;
    UiSprite *slots[SLOT_COUNT];
    UiSprite *eraseButtons[SLOT_COUNT];
    u8 column;
    u8 outcome;
} SlotScreen;

extern SlotScreen *data_ov004_02293bf4;
extern u8 data_ov004_02293bf0;

#endif
