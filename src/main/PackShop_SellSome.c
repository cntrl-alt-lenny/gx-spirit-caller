#include "game/scene2d.h"

extern void func_020a9950(u32 seed); /* seed the generator with the frame number */
extern int func_020a991c(void); /* next random value, 0 to 32767 */

#define PACK_AT(base) ((SavedPack *)((base) + 0x156c))

void PackShop_SellSome(void) {
    int i;
    int sold;
    unsigned char *base;

    func_020a9950(gSharedState.frame);
    /* Starting at packs changes the address calculation. Keep the save base here. */
    base = (unsigned char *)&gSave;
    for (i = 0; i < 26; i++, base += sizeof(SavedPack)) {
        switch (PACK_AT(base)->state) {
        case 0:
            continue;
        case 1:
            sold = func_020a991c() % 4;
            break;
        case 2:
            sold = func_020a991c() % 4 + 1;
            break;
        case 3:
        case 4:
            sold = func_020a991c() % 4 + 2;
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
