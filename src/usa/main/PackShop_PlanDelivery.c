#include "../game/scene2d.h"

extern void Runtime_SetRandomSeed(u32 seed); /* seed the generator with the frame number */
extern int rand(void); /* next random value, 0 to 32767 */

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
