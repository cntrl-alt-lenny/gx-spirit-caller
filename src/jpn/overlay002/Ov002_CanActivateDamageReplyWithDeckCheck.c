#include "../game/ov002_effect_steps.h"

enum { ICON_CONTINUOUS = 4 };

extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);
extern int Ov002_GetEffectDamageSides(Ov002Effect *self);

/* Reply to a damaging effect of a monster, or of a Spell or Trap being played that is not
 * Continuous. Damage Polylizer needs a card in both decks, Fusion Guard one in the Fusion Deck. */
int Ov002_CanActivateDamageReplyWithDeckCheck(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_IsMonster(previous->id) == 0) {
        if (previous->category != 0) {
            return 0;
        }
        if (Card_GetIcon(previous->id) == ICON_CONTINUOUS) {
            return 0;
        }
    }
    switch (effect->id) {
    case DAMAGE_POLYLIZER:
        if (DUEL.players[0].deckCount == 0) {
            return 0;
        }
        if (DUEL.players[1].deckCount == 0) {
            return 0;
        }
        break;
    case FUSION_GUARD:
        if (DUEL.players[effect->player & 1].extraCount == 0) {
            return 0;
        }
        break;
    }
    return Ov002_GetEffectDamageSides(previous) > 0;
}
