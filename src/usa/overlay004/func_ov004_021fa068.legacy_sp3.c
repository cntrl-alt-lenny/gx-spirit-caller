#include "ov004_wifi.h"

void func_ov004_021fa068(void *obj, int top)
{
    int x;
    int y;
    int count;
    int i;
    int attr;

    count = func_ov004_021fe210(obj);
    for (i = 0; i < count; i++) {
        func_ov004_021fdf18(obj, i, &x, &y);
        if (y >= top && y < 0xc0) {
            attr = 0;
        } else {
            attr = 0x200;
        }
        func_ov004_021fe158(obj, i, attr, 0);
    }
}
