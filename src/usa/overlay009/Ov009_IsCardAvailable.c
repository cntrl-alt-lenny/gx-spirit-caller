#include "../game/ov009_core.h"

/* The pack it comes from, from 1; can be 0, also for a card found by password (EUR: card 4046). */
extern u32 Card_GetPack(int id);
extern int Card_WasObtained(int id);         /* not 0: the player has obtained it */

/* Can the card be bought? Yes if the player has obtained it before, or if the bit of its pack is
 * set: in gSave.unk1864 Store_ChooseScripts keeps one for each of packs 1 to 26 of which it has
 * found at least 80 percent of the cards collected. */
int Ov009_IsCardAvailable(Keypad *keypad, int card) {
    int pack = Card_GetPack(card);

    if (Card_WasObtained(card) != 0) {
        return 1;
    }
    return ((1 << (pack - 1)) & gSave.unk1864) != 0;
}
