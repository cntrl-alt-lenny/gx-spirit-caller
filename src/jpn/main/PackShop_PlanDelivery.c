#include "../game/scene2d.h"

extern void func_020a985c(u32 seed); /* seed the generator with the frame number */
extern int func_020a9828(void); /* next random value, 0 to 32767 */

void PackShop_PlanDelivery(void) {
    int i;
    int threshold;

    func_020a985c(gSharedState.frame);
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
            gSave.packs[i].delivery = func_020a9828() % 21 + 20;
        }
    }
}
