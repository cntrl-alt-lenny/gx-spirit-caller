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

typedef struct {
    UiSprite *window;
    UiSprite *text;
    UiSprite *buttons[DIALOG_BUTTONS];
    UiCanvas *canvas;
    UiTask *task;
    u16 shownFrames;
    s8 brightness;
    s8 answer;
    u8 kind;
    u8 closingFrames;
    u8 dims;
    u8 reserved1f;
} Dialog;

extern Dialog *data_ov004_02293c44;

/* Opens the window. The character at `index` of the message, if that is not
 * negative, becomes `digit`. */
extern void func_ov004_021fa898(int message, int kind, BOOL dims, int index, int digit);
/* Tasks: slides the window in, and removes it. */
extern void func_ov004_021fa6d8(UiTask *task, void *arg);
extern void func_ov004_021fa020(UiTask *task, void *arg);

#endif
