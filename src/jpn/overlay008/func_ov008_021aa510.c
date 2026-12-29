#include "../game/ov008_core.h"

/* Update the percentage of each pack the player has obtained. */
void Ov008_UpdatePackCollectionRates(void) {
    int cards[MAX_PACK_CARDS];
    int i, j, count;

    for (i = 0; i < gOv008_Shop.packCount; i++) {
        count = 0;
        Pack_ListCards(gOv008_Shop.packs[i].id, cards, MAX_PACK_CARDS);
        for (j = 0; cards[j] != 0; j++) {
            if (Card_WasObtained(cards[j]) != 0) {
                count++;
            }
        }
        gOv008_Shop.packs[i].percent = j == 0 ? 0 : count * 100 / j;
    }
}
