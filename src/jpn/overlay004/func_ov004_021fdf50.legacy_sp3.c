#include "ov004_wifi.h"

static inline void SetPriority(UiOam *entry, int value) {
    entry->attr2 = (entry->attr2 & ~0xc00) | (value << 10);
}

void func_ov004_021fdf50(UiSprite *obj, int index, int value) {
    UiOam *entries = obj->oam;
    int i;

    if (index >= 0) {
        entries[index].attr2 = (entries[index].attr2 & ~0xc00) | (value << 10);
        return;
    }
    for (i = 0; i < obj->count; i++) {
        SetPriority(&entries[i], value);
    }
}
