#include "game/runtime_state.h"
#include "game/shop_stock.h"
#include "game/scene2d.h"
#include "game/ov008_core.h"

/* Each pack on sale whose stock is below its threshold (15 for an old pack, 20 for PACK_NEW, 25
 * for PACK_NEWER and PACK_NEWEST) gets a delivery of 20 to 40 copies. */
void PackShop_PlanDelivery(void) {
    int i;
    int threshold;

    Runtime_SetRandomSeed(gSharedState.frame);
    for (i = 0; i < 26; i++) {
        int state = gSave.packs[i].state;

        if (state == PACK_NOT_ON_SALE) {
            continue;
        }
        switch (state) {
        default:
            threshold = 15;
            break;
        case PACK_NEW:
            threshold = 20;
            break;
        case PACK_NEWER:
        case PACK_NEWEST:
            threshold = 25;
            break;
        }
        if (gSave.packs[i].stock < threshold) {
            gSave.packs[i].delivery = rand() % 21 + 20;
        }
    }
}
