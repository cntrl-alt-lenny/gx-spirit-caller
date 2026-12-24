#include "ov004_wifi.h"

void Ov004_MakeRect(const UiPoint *corner, const UiPoint *size, UiRect *out) {
    out->left = corner->x;
    out->top = corner->y;
    out->right = corner->x + size->x;
    out->bottom = corner->y + size->y;
}
