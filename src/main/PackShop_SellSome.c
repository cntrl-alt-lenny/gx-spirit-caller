#include "game/runtime_state.h"
#include "game/shop_stock.h"
#include "game/scene2d.h"
#include "game/ov008_core.h"

/* Sells some of each pack on sale: 0 to 3 copies of an old one, 1 to 4 of a new one, 2 to 5 of the
 * two newest kinds. The stock does not go below 0. */
void PackShop_SellSome(void) {
    int i;
    int sold;
    unsigned char *base;

    Runtime_SetRandomSeed(gSharedState.frame);
    /* Starting at packs changes the address calculation. Keep the save base here. */
    base = (unsigned char *)&gSave;
    for (i = 0; i < PACK_COUNT; i++, base += sizeof(SavedPack)) {
        switch (PACK_AT(base)->state) {
        case PACK_NOT_ON_SALE:
            continue;
        case PACK_OLD:
            sold = rand() % 4;
            break;
        case PACK_NEW:
            sold = rand() % 4 + 1;
            break;
        case PACK_NEWER:
        case PACK_NEWEST:
            sold = rand() % 4 + 2;
            break;
        default:
            sold = 0;
            break;
        }
        if (PACK_AT(base)->stock < sold) {
            PACK_AT(base)->stock = 0;
        } else {
            PACK_AT(base)->stock = PACK_AT(base)->stock - sold;
        }
    }
}
