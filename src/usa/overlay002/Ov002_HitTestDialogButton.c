#include "../game/ov002_dialog.h"

int Ov002_HitTestDialogButton(Ov002DialogButton *button, int x, int y) {
    int width, height;

    if (button->active == 0) {
        return 0;
    }
    Ov002_GetDialogButtonSize(button, &width, &height);
    int left = button->x * 8;
    if (x >= left && x < width + left) {
        int top = button->y * 8;
        if (y >= top && y < height + top) {
            return 1;
        }
    }
    return 0;
}
