#include "../game/runtime_state.h"
#include "../game/shop_stock.h"
#include "../game/scene2d.h"

/*
 * Runtime_SetRandomSeed  seed the generator with the frame number
 * rand  next random value, 0 to 32767
 */

#define PACK_AT(base) ((SavedPack *)((base) + 0x156c))

void PackShop_SellSome(void) {
    int i;
    int sold;
    unsigned char *base;

    Runtime_SetRandomSeed(gSharedState.frame);
    /* Starting at packs changes the address calculation. Keep the save base here. */
    base = (unsigned char *)&gSave;
    for (i = 0; i < 26; i++, base += sizeof(SavedPack)) {
        switch (PACK_AT(base)->state) {
        case 0:
            continue;
        case 1:
            sold = rand() % 4;
            break;
        case 2:
            sold = rand() % 4 + 1;
            break;
        case 3:
        case 4:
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
