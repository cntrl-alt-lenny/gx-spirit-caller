#ifndef OV004_SETUP_DIALOG_H
#define OV004_SETUP_DIALOG_H

/* The window with a message and up to two buttons that slides in from below.
 * It can darken the screen behind it. */

#include "ov004_setup_ui.h"

#define DIALOG_BUTTONS 2
#define DIALOG_DIMMED (-12)         /* brightness of the screen behind it */

/* Answers besides the number of a button. */
enum {
    DIALOG_OPENING = -2,
    DIALOG_WAITING = -1
};

#endif
