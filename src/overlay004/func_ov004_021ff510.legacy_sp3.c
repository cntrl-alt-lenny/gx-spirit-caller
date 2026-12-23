#include "ov004_wifi.h"

void func_ov004_021ff510(const UiPoint *pos, const UiPoint *size, UiRect *rect) {
    rect->left = pos->x;
    rect->top = pos->y;
    rect->right = pos->x + size->x;
    rect->bottom = pos->y + size->y;
}
