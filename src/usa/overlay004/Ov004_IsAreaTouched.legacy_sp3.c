#include "ov004_wifi.h"

BOOL Ov004_IsAreaTouched(const UiArea *area) {
    UiRect rect;

    rect.left = area->x;
    rect.top = area->y;
    rect.right = area->x + area->width;
    rect.bottom = area->y + area->height;
    return Ov004_IsRectTouched(&rect);
}
