#include "../game/ov002_dialog.h"

extern void Ov002_GetDialogButtonSize(Ov002DialogButton *button, int *width, int *height);

int Ov002_HitTestDialogButton(Ov002DialogButton *button, int x, int y) {
    int width, height;

    if (button->active == 0) {
        return 0;
    }
    Ov002_GetDialogButtonSize(button, &width, &height);
    int left = button->x * 8;
    if (x < left) {
        goto fail;
    }
    if (x >= width + left) {
        goto fail;
    }
    int top = button->y * 8;
    if (y < top) {
        goto fail;
    }
    if (y >= height + top) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}
