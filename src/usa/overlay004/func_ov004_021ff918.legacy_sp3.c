#include "ov004_wifi.h"

BOOL func_ov004_021ff918(const UiRect *r)
{
    InputWork *w = data_ov004_02293a34;

    if (!w->penUp)
        return 0;
    if (r->left > w->point.x)
        return 0;
    if (r->right < w->point.x)
        return 0;
    if (r->top > w->point.y)
        return 0;
    return r->bottom >= w->point.y ? 1 : 0;
}
