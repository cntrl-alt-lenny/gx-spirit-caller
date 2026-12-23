#include "ov004_wifi.h"

extern const u8 data_ov004_02208f60[];
extern const UiPoint data_ov004_02208f64;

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

void func_ov004_021e3030(int type)
{
    data_ov004_02293ac4 = func_ov004_021ff97c(0xc, 4);
    data_ov004_02293ac4->type = type;
    data_ov004_02293ac4->oam = func_ov004_021fe7f0(0, 0x47);
    SetPriority(data_ov004_02293ac4->oam, 1);
    SetModePalette(data_ov004_02293ac4->oam, 0, data_ov004_02208f60[type]);
    SetPosition(data_ov004_02293ac4->oam, data_ov004_02208f64.x, data_ov004_02208f64.y);
    data_ov004_02293ac4->task = func_ov004_02200b60(1, func_ov004_021e2efc, 0, 0x78);
}
