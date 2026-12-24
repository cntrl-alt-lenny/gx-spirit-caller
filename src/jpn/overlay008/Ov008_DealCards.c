#include "../game/ov008_core.h"

/* Draws the five cards of a bought copy: four different common ones, and one of the rarity of the
 * copy at the end. Pack.luck helps the player: it counts for each rarity how often in a row the
 * card was one that the player had already (for the common ones: the first three). After the second
 * time the next card is one that is missing, if there is any. */
void Ov008_DealCards(u16 *cards, int number) {
    int all[MAX_PACK_CARDS], missing[MAX_PACK_CARDS];
    int row = Ov008_GetBoughtPack(number);
    u8 rarity = Ov008_TakeCopyRarity(number);
    u8 known = 0;
    u16 missingCount, allCount;
    int i, j;
    int again, useMissing;
    u8 luck;
    PackShop *shop;

    if (gOv008_OpeningPage.openAllTouched == 0) {
        Script_SetSharedValue(SHARED_RARITY, rarity);
    }
    missingCount = Ov008_ListPackCards(row, missing, CARDS_COMMON | CARDS_MISSING);
    allCount = Ov008_ListPackCards(row, all, CARDS_COMMON);
    /* The address of the pack without the 0x10 bytes before `packs`, as the original keeps it. */
    shop = (PackShop *)((Pack *)&gOv008_Shop + row);
    for (i = 0; i < CARDS_IN_PACK; i++) {
        again = 1;
        useMissing = 0;
        switch (i) {
        case 4:
            missingCount = (1 << rarity) | CARDS_MISSING;
            missingCount = Ov008_ListPackCards(row, missing, missingCount);
            allCount = 1 << rarity;
            allCount = Ov008_ListPackCards(row, all, allCount);
            luck = (shop->packs[0].luck >> TWO_BITS(rarity)) & 3;
            if (missingCount != 0 && luck >= 2) {
                useMissing = 1;
                shop->packs[0].luck &= ~(3 << TWO_BITS(rarity));
            }
            if (useMissing) {
                cards[i] = missing[Ov008_Rand() % missingCount];
            } else {
                cards[i] = all[Ov008_Rand() % allCount];
                if (Card_WasObtained(cards[i])) {
                    shop->packs[0].luck &= ~(3 << TWO_BITS(rarity));
                    luck++;
                    shop->packs[0].luck |= (luck & 3) << TWO_BITS(rarity);
                } else {
                    shop->packs[0].luck &= ~(3 << TWO_BITS(rarity));
                }
            }
            break;
        case 3:
            if (known == 3) {
                if (missingCount) {
                    luck = shop->packs[0].luck & 3;
                    if (luck >= 2) {
                        shop->packs[0].commonLuck = 0;
                        useMissing = 1;
                    } else {
                        shop->packs[0].commonLuck = (u8)(luck + 1);
                    }
                }
            } else {
                shop->packs[0].commonLuck = 0;
            }
            if (useMissing) {
                cards[i] = missing[Ov008_Rand() % missingCount];
                break;
            }
            /* As the first three. */
        case 0:
        case 1:
        case 2:
            do {
                cards[i] = all[Ov008_Rand() % allCount];
                for (j = 0; j < i; j++) {
                    if (cards[i] == cards[j]) {
                        break;
                    }
                }
                if (j == i) {
                    again = 0;
                }
            } while (again);
            if (Card_WasObtained(cards[i])) {
                known++;
            }
            break;
        }
    }
    gOv008_OpeningPage.rarity = rarity;
}
