#include "game/card_ids.h"
#include "../game/ov002_field.h"
#include "../game/ov002_summon_view.h"

extern int Card_IsMonster(int id);

/* Returns the view used when the card is summoned. A card that is not a monster, in a slot
   without flag bit 10, gets that of Magical Hats. */
void *Ov002_GetSummonView(int unused, int cardId, int allowFallback, int player, int slot) {
    int lookupId = cardId;

    if (Card_IsMonster(cardId) == 0) {
        if (player >= 0 && slot >= 0) {
            if (!((SLOT(player, slot).flags >> 10) & 1)) {
                lookupId = MAGICAL_HATS;
            }
        }
    }
    void *view = Ov002_FindSummonView(lookupId);
    if (allowFallback == 0) {
        return view;
    }
    if (view != 0) {
        return view;
    }
    return Ov002_FindSummonView(BLUE_EYES_WHITE_DRAGON_0FA7);
}
