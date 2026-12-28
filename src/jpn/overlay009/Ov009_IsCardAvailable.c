#include "../game/ov009_core.h"

/* Packs start at 1. Some cards have no pack and give 0. */
extern u32 Card_GetPack(int id);
extern int Card_WasObtained(int id);         /* not 0: the player has obtained it */

/* Allow cards previously obtained or from a pack marked at least 80% collected. */
int Ov009_IsCardAvailable(Keypad *keypad, int card) {
    int pack = Card_GetPack(card);

    if (Card_WasObtained(card) != 0) {
        return 1;
    }
    return ((1 << (pack - 1)) & gSave.collectedPacks) != 0;
}
