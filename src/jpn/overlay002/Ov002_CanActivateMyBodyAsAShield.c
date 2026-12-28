#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CanEffectDestroyMonster(Ov002Effect *effect);

/* Answers the other player's effect if it could destroy a monster.
 * A card that is not a monster must be in handler category 0. */
int Ov002_CanActivateMyBodyAsAShield(Ov002Effect *effect, Ov002Effect *replyTo) {
    if (replyTo == 0) {
        return 0;
    }
    if (replyTo->player == effect->player) {
        return 0;
    }
    /* one test with && so that there is a single call below */
    if (Card_IsMonster(replyTo->id) == 0 && replyTo->category != 0) {
        return 0;
    }
    return Ov002_CanEffectDestroyMonster(replyTo);
}
