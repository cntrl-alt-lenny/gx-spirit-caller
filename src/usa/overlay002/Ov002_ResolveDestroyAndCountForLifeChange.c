#include "../game/ov002_effect_steps.h"

extern unsigned int Ov002_CountSetBits(unsigned int bits);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern int Ov002_GetFittingSlots(void *effect);

int Ov002_ResolveDestroyAndCountForLifeChange(Ov002Effect *effect) {
    int mask;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        mask = Ov002_GetFittingSlots(effect);
        EFFECTS.targetIndex = Ov002_CountSetBits(mask & Ov002_DestroySlots(effect, mask));
        return 0x7f;
    case 0x7f:
        switch (effect->id) {
        case ENCHANTED_ARROW:
            Ov002_DealEffectDamage(effect, 1 - effect->player, EFFECTS.targetIndex * 500);
            break;
        case THUNDER_CRASH:
            Ov002_DealEffectDamage(effect, 1 - effect->player, EFFECTS.targetIndex * 300);
            break;
        case TOKEN_THANKSGIVING:
            Ov002_QueueGainLifePoints(effect->player, EFFECTS.targetIndex * 800);
            break;
        case GRYPHONS_FEATHER_DUSTER:
            Ov002_QueueGainLifePoints(effect->player, EFFECTS.targetIndex * 500);
            break;
        case TOKEN_FEASTEVIL:
            Ov002_DealEffectDamage(effect, 1 - effect->player, EFFECTS.targetIndex * 300);
            break;
        case CYCLONE_BOOMERANG:
            Ov002_DealEffectDamage(effect, 1 - (effect->player ^ effect->swapPlayer),
                    EFFECTS.targetIndex * 100);
            break;
        }
        return 0;
    }
    return 0;
}
