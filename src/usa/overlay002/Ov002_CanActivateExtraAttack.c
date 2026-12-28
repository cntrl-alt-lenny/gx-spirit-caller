#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateExtraAttack(Ov002Effect *effect, Ov002Effect *context) {
    Ov002CardWord *entry = &SLOT(effect->player, effect->slot).card;

    if (effect->copy != COPY_AT(entry)) {
        return 0;
    }
    if (Ov002_SlotHasEffectKind(effect->player, effect->slot,
            EFFECT_KEY_EXTRA_ATTACK, 2) != 0) {
        return 0;
    }
    if (((SLOT(effect->player, effect->slot).flags >> 23) & 1)) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
