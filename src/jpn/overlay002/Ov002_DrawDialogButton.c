#include "../game/ov002_strings.h"
#include "../game/ov002_dialog.h"

#include <nitro/g2.h>

static inline int isPressed(Ov002DialogButton *button) {
    if (button->active != 0 && button->pressTicks != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* Write the map of a button. Its two pictures follow each other: plain, then highlighted.
 * A pressed button switches between them every four ticks. */
void Ov002_DrawDialogButton(Ov002DialogButton *button) {
    int width, height;
    int picture, tile;
    char *map;
    int y, x;

    if (button->active == 0 || button->label == DIALOG_PHASE_BUTTON) {
        return;
    }
    Ov002_GetDialogButtonSize(button, &width, &height);
    if (isPressed(button)) {
        picture = !(button->pressTicks & 4);
    } else {
        picture = button->highlight;
    }
    tile = (picture * ((width / 8 * height) / 8) + button->tiles / 64) |
            (gOv002_DialogButtonStyles[button->label].palette << 12);
    if (button->label >= DIALOG_PREVIOUS) {
        map = (char *)G2S_GetBG2ScrPtr();
    } else {
        map = (char *)G2S_GetBG3ScrPtr();
    }
    for (y = 0; y < height / 8; y++) {
        for (x = 0; x < width / 8; x++) {
            int row = button->y + y;
            int column = button->x + x;
            ((u16 *)(map + (row << 6)))[column] = tile;
            tile++;
        }
    }
}

/* The file name and the palette use the same label index. */
const Ov002ButtonKind gOv002_DialogButtonStyles[] = {
    { gOv002_DialogButtonNameOk, 3 },
    { gOv002_DialogButtonBackName, 3 },
    { gOv002_DialogButtonYesName, 3 },
    { gOv002_DialogButtonYesName, 3 },
    { gOv002_DialogButtonNameNo, 3 },
    { gOv002_DialogButtonNameNo, 3 },
    { gOv002_DialogButtonName_Space, 3 },
    { gOv002_ButtonNameCoin0, 3 },
    { gOv002_DialogButtonNameCoin1, 3 },
    { gOv002_DialogButtonNameResult, 5 },
    { gOv002_DialogButtonNameOk, 3 },
    { gOv002_ButtonNameOk2, 3 },
    { gOv002_DialogButtonBackName, 3 },
    { gOv002_DialogButtonBackName, 3 },
    { gOv002_DialogButtonNameDecide, 3 },
    { 0, 3 },
    { gOv002_DialogButtonNameLeft, 3 },
    { gOv002_DialogButtonNameRight, 3 },
};
