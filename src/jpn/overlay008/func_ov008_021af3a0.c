#include "../game/ov008_core.h"

/* The RARITY_ of a bought copy, at least 1. Its two bits are cleared, which also marks the copy as
 * gone for Ov008_FinishOpeningPage. */
int Ov008_TakeCopyRarity(int number) {
    int row = Ov008_GetBoughtPack(number);
    int wanted = Ov008_GetBoughtCopy(number);
    int i;
    int count = 0;
    u32 rarity;

    for (i = 0; i < MAX_COPIES; i++) {
        if (gOv008_Shop.packs[row].ordered[i / 32] & (1 << (i % 32))) {
            if (count == wanted) {
                break;
            }
            count++;
        }
    }
    rarity = gOv008_Shop.packs[row].rarities[i / 16] >> TWO_BITS(i % 16);
    gOv008_Shop.packs[row].rarities[i / 16] &= ~(3 << TWO_BITS(i % 16));
    rarity &= 3;
    if (rarity == 0) {
        rarity++;
    }
    return rarity;
}
