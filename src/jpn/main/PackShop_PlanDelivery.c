#include "../game/runtime_state.h"
#include "../game/shop_stock.h"
#include "../game/scene2d.h"

/*
 * Runtime_SetRandomSeed  seed the generator with the frame number
 * rand  next random value, 0 to 32767
 */

void PackShop_PlanDelivery(void) {
    int i;
    int threshold;

    Runtime_SetRandomSeed(gSharedState.frame);
    for (i = 0; i < 26; i++) {
        int state = gSave.packs[i].state;

        if (state == 0) {
            continue;
        }
        switch (state) {
        default:
            threshold = 15;
            break;
        case 2:
            threshold = 20;
            break;
        case 3:
        case 4:
            threshold = 25;
            break;
        }
        if (gSave.packs[i].stock < threshold) {
            gSave.packs[i].delivery = rand() % 21 + 20;
        }
    }
}
