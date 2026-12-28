#include "../game/ov002_chain.h"
#include "game/card_ids.h"

extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

/* If the next link is Dark Deal, replace this effect with a random discard unless negated. */
int Ov002_ResolveEffect(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002EffectHandler handler;
    Ov002EffectRecord *record;

    if (effect->modifiedByReply && effect[1].id == DARK_DEAL) {
        if (!effect->effectNegated) {
            Ov002_RequestRandomDiscard(1 - effect->player, 1, 1);
        }
        effect->sendToGrave = 1;
        return 0;
    }
    record = Ov002_FindEffectRecord(effect);
    if (record == 0 || (handler = record->resolve) == 0) {
        return 0;
    }
    return handler(effect, previous);
}
