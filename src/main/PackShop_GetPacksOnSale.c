/* Each even school level adds a pack. The switch falls through to include earlier levels. */
#include "game/shop_stock.h"
#include "game/system_calls.h"
#include "game/save_io.h"

unsigned int PackShop_GetPacksOnSale(void) {
    unsigned int onSale = 0;
    int i;
    int level;

    for (i = 0; i < 4; i++) {
        onSale |= 1 << i;
    }
    level = SAVE_SPLIT_U16(0x9f0, level);
    if (level > 28) {
        level = 28;
    }
    if (level % 2 != 0) {
        level--;
    }
    switch (level) {
    case 28:
        onSale |= PACK_BIT(26);
    case 26:
        onSale |= PACK_BIT(25);
    case 24:
        onSale |= PACK_BIT(24);
    case 22:
        onSale |= PACK_BIT(23);
    case 20:
        onSale |= PACK_BIT(22);
    case 18:
        onSale |= PACK_BIT(20);
    case 16:
        onSale |= PACK_BIT(18);
    case 14:
        onSale |= PACK_BIT(15);
    case 12:
        onSale |= PACK_BIT(13);
    case 10:
        onSale |= PACK_BIT(11);
    case 8:
        onSale |= PACK_BIT(10);
    case 6:
        onSale |= PACK_BIT(9);
    case 4:
        onSale |= PACK_BIT(7);
    case 2:
        onSale |= PACK_BIT(5);
    }
    if ((u32)SAVE_STATE.data.system.chapter >= 7) {
        onSale |= PACK_BIT(8);
    }
    if ((u32)SAVE_STATE.data.system.chapter >= 24) {
        onSale |= PACK_BIT(12);
    }
    if ((u32)SAVE_STATE.data.system.chapter >= 40) {
        onSale |= PACK_BIT(19);
    }
    if ((u32)SAVE_STATE.data.system.chapter >= 45) {
        onSale |= PACK_BIT(21);
    }
    if (SysWork_CheckFirstShip()) {
        if ((u32)SAVE_STATE.data.system.chapter >= 11) {
            onSale |= PACK_BIT(6);
        }
        if ((u32)SAVE_STATE.data.system.chapter >= 18) {
            onSale |= PACK_BIT(16);
        }
    }
    if (SysWork_CheckSecondShip()) {
        if ((u32)SAVE_STATE.data.system.chapter >= 24) {
            onSale |= PACK_BIT(14);
        }
        if ((u32)SAVE_STATE.data.system.chapter >= 32) {
            onSale |= PACK_BIT(17);
        }
    }
    return onSale;
}
