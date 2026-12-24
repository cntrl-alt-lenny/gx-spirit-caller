#include "ov004_wifi.h"

/* Whether the stylus was lifted inside the rectangle. */
BOOL Ov004_IsRectReleased(const UiRect *rect) {
    InputWork *input = gOv004_Input;

    if (!input->penUp) {
        return FALSE;
    }
    if (rect->left > input->point.x) {
        return FALSE;
    }
    if (rect->right < input->point.x) {
        return FALSE;
    }
    if (rect->top > input->point.y) {
        return FALSE;
    }
    return rect->bottom >= input->point.y ? TRUE : FALSE;
}
