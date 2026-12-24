#include "../game/ov006_core.h"

/* The button at a point of the screen; each is 56 by 24 pixels. */
void Ov006_FindTouchedDialogButton(Dialog *dialog, int x, int y, DialogTouch *touched) {
    int i;
    int count;

    touched->kind = TOUCH_NONE;
    touched->button = 0;
    count = dialog->columns;
    for (i = 0; i < count; i++) {
        int middleX = dialog->x + dialog->width * 8 / 2;
        int middleY = dialog->y + dialog->height * 8 - 22;

        middleX += (1 - count + i * 2) * DIALOG_BUTTON_STEP / 2;
        if (x >= middleX - 28 && y >= middleY - 12 && x <= middleX + 28 && y <= middleY + 12) {
            touched->kind = TOUCH_BUTTON;
            touched->button = i;
            return;
        }
    }
    touched->kind = TOUCH_NONE;
}
