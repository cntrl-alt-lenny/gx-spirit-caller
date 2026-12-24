#include "ov004_wifi.h"

void Ov004_SetRect(int left, int top, int right, int bottom, UiRect *out) {
    out->left = left;
    out->top = top;
    out->right = right;
    out->bottom = bottom;
}
