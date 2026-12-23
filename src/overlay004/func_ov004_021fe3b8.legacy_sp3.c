#include "ov004_wifi.h"

static inline void SetEffect(UiOam *obj, int effect, int param) {
    if (effect != 0x100 && effect != 0x300) {
        obj->attr01 = (obj->attr01 & 0xc1fffcff) | effect;
    } else {
        obj->attr01 = (obj->attr01 & 0xc1fffcff) | effect | (param << 25);
    }
}

void func_ov004_021fe3b8(UiSprite *block, int index, int effect, int param) {
    UiOam *objs = block->oam;

    if (index >= 0) {
        SetEffect(&objs[index], effect, param);
    } else {
        for (index = 0; index < block->count; index++) {
            SetEffect(&objs[index], effect, param);
        }
    }
}
