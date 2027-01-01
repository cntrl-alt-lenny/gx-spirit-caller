#include "game/card_properties.h"
#include "game/ov009_core.h"

/* Allow cards previously obtained or from a pack marked at least 80% collected. Packs count from
 * 1; a card without a pack has 0. */
int Ov009_IsCardAvailable(Keypad *keypad, int card) {
    int pack = Card_GetPack(card);

    if (Card_WasObtained(card) != 0) {
        return 1;
    }
    return ((1 << (pack - 1)) & gSave.collectedPacks) != 0;
}
