#include "game/ov008_core.h"

/* Fills the rows with the packs on sale, from the saved game. Before that the stock goes down once
 * each from 8 and from 11 of the 16 parts of the day, and on a new day the rarities are new. */
void Ov008_LoadPacks(void) {
    Pack *pack = gOv008_Shop.packs;
    int i;
    int time;
    int day;
    int count = 0;
    SavedPack *saved;

    day = func_02019034();
    time = func_02019124();
    if (func_02013998(time) >= 8 && !(data_02104f4c.shopFlags & SHOP_FLAG_TIME_8)) {
        func_02009f50();
        data_02104f4c.shopFlags++;
        data_02104f4c.shopFlags |= SHOP_FLAG_TIME_8;
    }
    if (func_02013998(time) >= 11 && !(data_02104f4c.shopFlags & SHOP_FLAG_TIME_11)) {
        func_02009f50();
        data_02104f4c.shopFlags++;
        data_02104f4c.shopFlags |= SHOP_FLAG_TIME_11;
    }

    for (i = 0; i < PACKS; i++) {
        func_02009a68(i + 1);
        if (gOv008_Shop.packsOnSale & (1 << i)) {
            pack->id = i + 1;
            pack->price = PACK_PRICE;
            /* Spirit 10 makes packs cheaper. */
            if (((data_02104f4c.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) == 10) {
                int percent = 0;

                switch (data_02104f4c.spiritStates[9].level) {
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
            pack->stock = data_02104f4c.packs[i].stock;
            pack->state = data_02104f4c.packs[i].state;
            pack->rarities[0] = data_02104f4c.packs[i].rarities[0];
            pack->rarities[1] = data_02104f4c.packs[i].rarities[1];
            pack->rarities[2] = data_02104f4c.packs[i].rarities[2];
            pack->rarities[3] = data_02104f4c.packs[i].rarities[3];
            pack->luck = data_02104f4c.packs[i].luck;
            count++;
            if (pack->stock != 0) {
                gOv008_Shop.hadStock = 1;
            }
            pack++;
        }
    }

    if (day != data_02104f4c.shopDay) {
        pack = gOv008_Shop.packs;
        for (i = 0; i < PACKS; i++) {
            if (gOv008_Shop.packsOnSale & (1 << i)) {
                func_02009ab0(i + 1);
                pack->rarities[0] = data_02104f4c.packs[i].rarities[0];
                pack->rarities[1] = data_02104f4c.packs[i].rarities[1];
                pack->rarities[2] = data_02104f4c.packs[i].rarities[2];
                pack->rarities[3] = data_02104f4c.packs[i].rarities[3];
                pack++;
            }
        }
    }
    gOv008_Shop.packCount = count;
    Ov008_CountCollected();
    data_02104f4c.shopDay = day;
    data_02104f4c.shopTime = time;
}
