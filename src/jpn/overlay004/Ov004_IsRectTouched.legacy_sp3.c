#include "ov004_wifi.h"

/* Whether the stylus was put down inside the rectangle now. */
BOOL Ov004_IsRectTouched(const UiRect *rect) {
    InputWork *input = gOv004_Input;

    if (!input->penDown) {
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
