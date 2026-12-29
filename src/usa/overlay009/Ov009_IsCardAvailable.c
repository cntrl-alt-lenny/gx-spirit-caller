#include "../game/card_properties.h"
#include "../game/ov009_core.h"

/* Card_WasObtained  not 0: the player has obtained it */

/* Card_GetPack  packs start at 1 and cards without a pack give 0. */

/* Allow cards previously obtained or from a pack marked at least 80% collected. */
int Ov009_IsCardAvailable(Keypad *keypad, int card) {
    int pack = Card_GetPack(card);

    if (Card_WasObtained(card) != 0) {
        return 1;
    }
    return ((1 << (pack - 1)) & gSave.collectedPacks) != 0;
}
