#include "ov004_wifi.h"

/* Whether the stylus was put down inside the rectangle now, or held long enough to count again. */
BOOL Ov004_IsRectRepeated(const UiRect *rect) {
    InputWork *input = gOv004_Input;

    if (!input->penRepeat) {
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
