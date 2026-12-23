#include "ov004_wifi.h"

extern u8 data_ov004_02209324[];

static inline void SetPosition(UiOam *obj, int x, int y)
{
    obj->attr01 = (obj->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021eed94(void)
{
    DigitScreen *work = data_ov004_0229395c;
    int i = (int)work->position > 3 ? 3 : (int)work->position;

    SetPosition(work->cursor, data_ov004_02209324[i * 3 + 2], 0x28);
}
