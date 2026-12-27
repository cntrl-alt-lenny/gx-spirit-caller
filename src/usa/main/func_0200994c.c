/* The first four packs never show the new mark. Stock rules change after two and four weeks. */
#include "../game/scene2d.h"

extern u16 SysWork_GetDay(void);
extern unsigned int SysWork_GetTime(void);
extern u32 PackShop_GetPacksOnSale(void);
extern void Pack_DrawRarities(int pack);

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
    case 0:
        gSave.packs[i].state = 4;
        gSave.packs[i].stock = 50;
        gSave.packs[i].firstDay = day;
        Pack_DrawRarities(i + 1);
        if (i >= 4) {
            gSave.packs[i].unk19 = 1;
        }
        break;
    case 4:
        gSave.packs[i].state = 3;
        break;
    case 3:
        if (day - gSave.packs[i].firstDay >= 14) {
            gSave.packs[i].state = 2;
        }
        if (day - gSave.packs[i].firstDay >= 28) {
            gSave.packs[i].state = 1;
        }
        break;
    case 2:
        if (day - gSave.packs[i].firstDay >= 28) {
            gSave.packs[i].state = 1;
        }
        break;
    }
}
