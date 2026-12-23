#include "ov004_wifi.h"

static inline void SetEffect(UiOam *oam, int effect)
{
    oam->attr01 = (oam->attr01 & ~0x3e000300) | effect;
}

void func_ov004_021fe484(UiSprite *obj)
{
    int side = 0;
    UiOam *oam;
    int i;

    for (i = 0, oam = obj->oam; i < obj->count; i++, oam++) {
        SetEffect(oam, 0x200);
    }
    func_ov004_02200260(obj);
    if ((u8 *)obj >= (u8 *)&data_ov004_02293c74[1]) {
        side = 1;
    }
    func_ov004_021fe96c(data_ov004_02293c74[side].pool, obj);
}
