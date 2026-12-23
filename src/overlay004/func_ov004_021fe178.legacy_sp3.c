#include "ov004_wifi.h"

void func_ov004_021fe178(UiSprite *table, int index, int *out_hi, int *out_lo) {
    UiOam *entries = table->oam;

    *out_hi = (entries[index].attr01 & 0x01ff0000) >> 16;
    *out_lo = entries[index].attr01 & 0xff;
}
