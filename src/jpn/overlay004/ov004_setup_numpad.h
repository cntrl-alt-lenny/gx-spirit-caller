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

/* Corners of the digits: three in each row, one in the last. */
extern const UiPoint gOv004_NumberPadKeyCorners[NUMPAD_DIGITS];

#endif
