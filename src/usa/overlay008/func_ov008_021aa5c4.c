#include "../game/ov008_core.h"

/* Fills the rows with the packs on sale, from the saved game. Before that the stock goes down once
 * each from 8 and from 11 of the 16 parts of the day, and on a new day the rarities are new. */
void Ov008_LoadPacks(void) {
    Pack *pack = gOv008_Shop.packs;
    int i;
    int time;
    int day;
    int count = 0;
    SavedPack *saved;

    day = SysWork_GetDay();
    time = SysWork_GetTime();
    if (Time_GetSlot(time) >= 8 && !(gSave.shopFlags & SHOP_FLAG_TIME_8)) {
        PackShop_SellSome();
        gSave.shopFlags++;
        gSave.shopFlags |= SHOP_FLAG_TIME_8;
    }
    if (Time_GetSlot(time) >= 11 && !(gSave.shopFlags & SHOP_FLAG_TIME_11)) {
        PackShop_SellSome();
        gSave.shopFlags++;
        gSave.shopFlags |= SHOP_FLAG_TIME_11;
    }

    for (i = 0; i < PACKS; i++) {
        Pack_TakeNewMark(i + 1);
        if (gOv008_Shop.packsOnSale & (1 << i)) {
            pack->id = i + 1;
            pack->price = PACK_PRICE;
            /* Spirit 10 makes packs cheaper. */
            if (((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) == 10) {
                int percent = 0;

                switch (gSave.spiritStates[9].level) {
                case 0:
                    percent = 4;
                    break;
                case 1:
                    percent = 9;
                    break;
                case 2:
                    percent = 15;
                    break;
                }
                pack->price = pack->price * (100 - percent) / 100;
            }
            pack->stock = gSave.packs[i].stock;
            pack->state = gSave.packs[i].state;
            pack->rarities[0] = gSave.packs[i].rarities[0];
            pack->rarities[1] = gSave.packs[i].rarities[1];
            pack->rarities[2] = gSave.packs[i].rarities[2];
            pack->rarities[3] = gSave.packs[i].rarities[3];
            pack->luck = gSave.packs[i].luck;
            count++;
            if (pack->stock != 0) {
                gOv008_Shop.hadStock = 1;
            }
            pack++;
        }
    }

    if (day != gSave.shopDay) {
        pack = gOv008_Shop.packs;
        for (i = 0; i < PACKS; i++) {
            if (gOv008_Shop.packsOnSale & (1 << i)) {
                Pack_DrawRarities(i + 1);
                pack->rarities[0] = gSave.packs[i].rarities[0];
                pack->rarities[1] = gSave.packs[i].rarities[1];
                pack->rarities[2] = gSave.packs[i].rarities[2];
                pack->rarities[3] = gSave.packs[i].rarities[3];
                pack++;
            }
        }
    }
    gOv008_Shop.packCount = count;
    Ov008_UpdatePackCollectionRates();
    gSave.shopDay = day;
    gSave.shopTime = time;
}
