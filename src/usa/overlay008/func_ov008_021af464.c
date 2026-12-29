#include "../game/ov008_core.h"

/* Lists the cards of a pack that have one of the wanted rarities (CARDS_...), with a 0 at the end,
 * and returns how many there are. */
int Ov008_ListPackCards(int row, int *cards, int kinds) {
    int packCards[MAX_PACK_CARDS];
    int count = 0;
    int i;

    Pack_ListCards(gOv008_Shop.packs[row].id, packCards, MAX_PACK_CARDS);
    for (i = 0; i < MAX_PACK_CARDS; i++) {
        if (packCards[i] == 0) {
            break;
        }
        switch (Card_GetRarity(packCards[i])) {
        case 4:
            if (kinds & CARDS_RARE) {
                if (kinds & CARDS_MISSING) {
                    if (Card_WasObtained(packCards[i]) == 0) {
                        cards[count++] = packCards[i];
                    }
                } else {
                    cards[count++] = packCards[i];
                }
            }
            break;
        case 3:
            if (kinds & CARDS_SUPER_RARE) {
                if (kinds & CARDS_MISSING) {
                    if (Card_WasObtained(packCards[i]) == 0) {
                        cards[count++] = packCards[i];
                    }
                } else {
                    cards[count++] = packCards[i];
                }
            }
            break;
        case 1:
        case 2:
            if (kinds & CARDS_ULTRA_RARE) {
                if (kinds & CARDS_MISSING) {
                    if (Card_WasObtained(packCards[i]) == 0) {
                        cards[count++] = packCards[i];
                    }
                } else {
                    cards[count++] = packCards[i];
                }
            }
            break;
        default:
            if (kinds & CARDS_COMMON) {
                if (kinds & CARDS_MISSING) {
                    if (Card_WasObtained(packCards[i]) == 0) {
                        cards[count++] = packCards[i];
                    }
                } else {
                    cards[count++] = packCards[i];
                }
            }
            break;
        }
    }
    cards[count] = 0;
    return count;
}
