#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

/* Whether the effect answers a damage event whose target is the other player. */
int Ov002_DidOpponentTakeBattleDamage(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (effect->event == EVENT_DAMAGE) {
        return ((DamageEvent *)&effect->value)->bits.target != effect->player;
    }
    return 0;
}
