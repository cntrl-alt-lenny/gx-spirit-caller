#include "game/ov002_dialog.h"

extern struct { char pad[0xd4]; int inputDelay; } data_ov002_022d0e4c;
extern Ov002Dialog data_ov002_022d10dc;
extern int data_ov002_022d008c[];
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_PressDialogButton(Ov002DialogButton *button) {
    if (button->label >= DIALOG_PREVIOUS) {
        button->pressTicks = DIALOG_PRESS_TICKS - 1;
        data_ov002_022d0e4c.inputDelay = data_ov002_022d0e4c.inputDelay < 2 ? 2 :
                data_ov002_022d0e4c.inputDelay;
        if (data_ov002_022d10dc.mode == PROMPT_OPTIONS) {
            Sound_PlayEffect(0x56, -1, 0, 3);
        } else {
            Sound_PlayEffect(0x38, -1, 0, 3);
        }
    } else {
        button->pressTicks = 1;
        data_ov002_022d0e4c.inputDelay = data_ov002_022d0e4c.inputDelay < DIALOG_INPUT_DELAY ?
                DIALOG_INPUT_DELAY : data_ov002_022d0e4c.inputDelay;
        switch (button->label) {
        case 1:
            Sound_PlayEffect(0x42, -1, 0, 1);
            break;
        case DIALOG_PHASE_BUTTON:
            if (button->value == data_ov002_022d008c[0x33e]) {
                Sound_PlayEffect(0x42, -1, 0, 1);
            } else {
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            break;
        default:
            Sound_PlayEffect(0x3a, -1, 0, 1);
            break;
        }
    }
}
