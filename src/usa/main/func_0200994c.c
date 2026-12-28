#include "../game/ov008_core.h"

extern u16 SysWork_GetDay(void);
extern unsigned int SysWork_GetTime(void);
extern u32 PackShop_GetPacksOnSale(void);
extern void Pack_DrawRarities(int pack);

/* Puts a pack on sale when its time has come, and lets it grow older after that: two weeks after the
 * first day it is only new, after four it is old. The first four packs never get the new mark. */
void Pack_UpdateState(int pack) {
    int i;
    u32 onSale;
    u32 day = SysWork_GetDay();

    SysWork_GetTime();
    onSale = PackShop_GetPacksOnSale();
    if (pack <= 0) {
        return;
    }
    i = pack - 1;
    if (!(onSale & (1 << i))) {
        return;
    }
    switch (gSave.packs[i].state) {
    case PACK_NOT_ON_SALE:
        gSave.packs[i].state = PACK_NEWEST;
        gSave.packs[i].stock = 50;
        gSave.packs[i].firstDay = day;
        Pack_DrawRarities(i + 1);
        if (i >= 4) {
            gSave.packs[i].newMark = 1;
        }
        break;
    case PACK_NEWEST:
        gSave.packs[i].state = PACK_NEWER;
        break;
    case PACK_NEWER:
        if (day - gSave.packs[i].firstDay >= 14) {
            gSave.packs[i].state = PACK_NEW;
        }
        if (day - gSave.packs[i].firstDay >= 28) {
            gSave.packs[i].state = PACK_OLD;
        }
        break;
    case PACK_NEW:
        if (day - gSave.packs[i].firstDay >= 28) {
            gSave.packs[i].state = PACK_OLD;
        }
        break;
    }
}
