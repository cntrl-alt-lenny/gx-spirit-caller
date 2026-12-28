#include "../game/save_io.h"

extern void Pack_DrawRarities(int pack);
extern struct {
    char pad00[0xa0];
    u16 level;
} data_0210585c;

#define PACK_AT(base) ((SavedPack *)((base) + (u32)&((Save *)0)->packs))

void PackShop_TakeDelivery(void) {
    int i;
    int bonus = 0;
    unsigned char *base;

    if (((SAVE_STATE.data.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) - 1 == 2) {
        switch (data_0210585c.level) {
        case 0:
            bonus = 5;
            break;
        case 1:
            bonus = 10;
            break;
        case 2:
            bonus = 20;
            break;
        }
    }
    /* Starting at packs changes the address calculation. Keep the save base here. */
    base = (unsigned char *)&gSave;
    for (i = 0; i < 26; i++, base += sizeof(SavedPack)) {
        PACK_AT(base)->stock = PACK_AT(base)->stock + (bonus + PACK_AT(base)->delivery);
        PACK_AT(base)->delivery = 0;
        if (PACK_AT(base)->stock > 50) {
            PACK_AT(base)->stock = 50;
        }
        Pack_DrawRarities(i + 1);
    }
}
