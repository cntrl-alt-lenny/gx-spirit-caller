#include "ov004_wifi.h"

BOOL func_ov004_021ffb30(const UiArea *src) {
    UiRect rect;

    rect.left = src->x;
    rect.top = src->y;
    rect.right = src->x + src->width;
    rect.bottom = src->y + src->height;
    return func_ov004_021ffc50(&rect);
}
