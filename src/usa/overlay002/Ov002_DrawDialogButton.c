#include "game/ov002_dialog.h"

#include <nitro/g2.h>

extern void Ov002_GetDialogButtonSize(Ov002DialogButton *button, s32 *width, s32 *height);
extern int data_ov002_022ca2cc[][2];

static inline int isPressed(Ov002DialogButton *button) {
    if (button->active != 0 && button->pressTicks != 0) {
        return 1;
    } else {
        return 0;
    }
}

void Ov002_DrawDialogButton(Ov002DialogButton *button) {
    int width, height;
    int frame, tile;
    char *base;
    int y, x;

    if (button->active == 0 || button->label == DIALOG_PHASE_BUTTON) {
        return;
    }
    Ov002_GetDialogButtonSize(button, &width, &height);
    if (isPressed(button)) {
        frame = !(button->pressTicks & 4);
    } else {
        frame = button->highlight;
    }
    tile = (frame * ((width / 8 * height) / 8) + button->tiles / 64) |
            (data_ov002_022ca2cc[button->label][0] << 12);
    if (button->label >= DIALOG_PREVIOUS) {
        base = (char *)G2S_GetBG2ScrPtr();
    } else {
        base = (char *)G2S_GetBG3ScrPtr();
    }
    for (y = 0; y < height / 8; y++) {
        for (x = 0; x < width / 8; x++) {
            int row = button->y + y;
            int col = button->x + x;
            ((u16 *)(base + (row << 6)))[col] = tile;
            tile++;
        }
    }
}
