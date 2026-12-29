#include "../game/ov008_core.h"

/* Moves the rarities of the copies that are left together, gives the player the cards and goes back
 * to the packs on the upper screen. */
void Ov008_FinishOpeningPage(void) {
    int bought = 0;
    int i, j, count, rarity;

    for (i = 0; i < gOv008_OpeningPage.count; i++) {
        bought |= 1 << Ov008_GetBoughtPack(i);
    }
    for (i = 0; i < PACKS; i++) {
        if (bought & (1 << i)) {
            u32 rarities[4] = {0, 0, 0, 0};

            count = 0;
            for (j = 0; j < MAX_COPIES; j++) {
                rarity = (gOv008_Shop.packs[i].rarities[j / 16] >> TWO_BITS(j % 16)) & 3;
                if (rarity > 0) {
                    rarities[count / 16] |= rarity << TWO_BITS(count % 16);
                    count++;
                }
            }
            gOv008_Shop.packs[i].rarities[0] = rarities[0];
            gOv008_Shop.packs[i].rarities[1] = rarities[1];
            gOv008_Shop.packs[i].rarities[2] = rarities[2];
            gOv008_Shop.packs[i].rarities[3] = rarities[3];
        }
    }
    for (i = 0; i < gOv008_OpeningPage.count * CARDS_IN_PACK; i++) {
        Card_Give(gOv008_OpeningPage.cards[i], 1);
        Card_SetPackMark(gOv008_OpeningPage.cards[i], 1);
    }
    Memory_FreeBlock(gOv008_OpeningPage.cards);
    gOv008_OpeningPage.cards = 0;
    Ov008_ShowCardInfo(0);
    Ov008_ShowPackInfo(0);
    Ov008_UpdatePackCollectionRates();
    Ov008_SetInfoPercent(gOv008_Shop.packs[0].percent);
}
