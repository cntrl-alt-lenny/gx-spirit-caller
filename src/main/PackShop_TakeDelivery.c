#include "game/deck.h"
#include "game/shop_stock.h"
#include "game/save_io.h"

void PackShop_TakeDelivery(void) {
    int i;
    int bonus = 0;
    unsigned char *base;

    if (((SAVE_STATE.data.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) - 1 == 2) {
        switch (SAVE_SPLIT_U16(0x9f0, spiritStates[2].level)) {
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
    for (i = 0; i < PACK_COUNT; i++, base += sizeof(SavedPack)) {
        PACK_AT(base)->stock = PACK_AT(base)->stock + (bonus + PACK_AT(base)->delivery);
        PACK_AT(base)->delivery = 0;
        if (PACK_AT(base)->stock > PACK_FULL_STOCK) {
            PACK_AT(base)->stock = PACK_FULL_STOCK;
        }
        Pack_DrawRarities(i + 1);
    }
}
