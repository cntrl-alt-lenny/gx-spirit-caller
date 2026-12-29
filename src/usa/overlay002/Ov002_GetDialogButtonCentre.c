#include "game/ov002_position.h"
#include "../game/ov002_dialog.h"

void Ov002_GetDialogButtonCentre(Ov002Point *out, Ov002DialogButton *button) {
    Ov002Point centre;
    int width, height;

    Ov002_GetDialogButtonSize(button, &width, &height);
    centre.x = button->x * 8 + width / 2;
    centre.y = button->y * 8 + height / 2;
    *out = centre;
}
