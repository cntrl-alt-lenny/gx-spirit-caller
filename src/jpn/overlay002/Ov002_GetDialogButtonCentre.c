#include "../game/ov002_dialog.h"

struct Point {
    int x;
    int y;
};

extern void Ov002_GetDialogButtonSize(Ov002DialogButton *button, int *width, int *height);

void Ov002_GetDialogButtonCentre(struct Point *out, Ov002DialogButton *button) {
    struct Point centre;
    int width, height;

    Ov002_GetDialogButtonSize(button, &width, &height);
    centre.x = button->x * 8 + width / 2;
    centre.y = button->y * 8 + height / 2;
    *out = centre;
}
