#include "ov004_wifi.h"

extern const u8 data_ov004_02208d00[];
extern const UiPoint data_ov004_02208d04;

static inline void SetPriority(UiOam *obj, int priority)
{
    obj->attr2 = (obj->attr2 & ~0xc00) | (priority << 10);
}

static inline void SetModePalette(UiOam *obj, int mode, int pal)
{
    obj->attr01 = (obj->attr01 & ~0xc00) | (mode << 10);
    obj->attr2 = (obj->attr2 & ~0xf000) | (pal << 12);
}

static inline void SetPosition(UiOam *obj, int x, int y)
{
    obj->attr01 = (obj->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e2e1c(int type)
{
    data_ov004_02293864 = func_ov004_021ff71c(0xc, 4);
    data_ov004_02293864->type = type;
    data_ov004_02293864->oam = func_ov004_021fe590(0, 0x47);
    SetPriority(data_ov004_02293864->oam, 1);
    SetModePalette(data_ov004_02293864->oam, 0, data_ov004_02208d00[type]);
    SetPosition(data_ov004_02293864->oam, data_ov004_02208d04.x, data_ov004_02208d04.y);
    data_ov004_02293864->task = func_ov004_02200900(1, func_ov004_021e2ce8, 0, 0x78);
}
