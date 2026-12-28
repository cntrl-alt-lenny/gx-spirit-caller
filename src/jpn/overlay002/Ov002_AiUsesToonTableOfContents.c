#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_effects.h"

extern int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);
extern int Card_TracksSpellActivation(int x);

/* Yes if the player has Toon World or Exodia in the deck, hand, grave or on the field, or a face-up card
 * that tracks Spells. */
int Ov002_AiUsesToonTableOfContents(Ov002Effect *effect) {
    int slot;

    if (Ov002_AiHasCardInDeckHandGraveOrField(effect->player, TOON_WORLD) != 0) {
        return 1;
    }
    if (Ov002_AiHasCardInDeckHandGraveOrField(effect->player, EXODIA_THE_FORBIDDEN_ONE) != 0) {
        return 1;
    }
    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        char *cursor = ROW_BYTES(effect->player) + slot * (int)sizeof(Ov002Slot);
        u32 id = CURSOR_SLOT(cursor).card.id;

        if (id != 0 && CURSOR_SLOT(cursor).faceUp != 0) {
            if (Card_TracksSpellActivation(id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
