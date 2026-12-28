#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Card_GetAttack(int id);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern Ov002CardRecord gOv002_DuelCardRecords[]; /* DUEL.records */

/* Unless negated, requests damage to the opponent equal to the printed ATK of the targeted copy. */
int Ov002_ResolveInfernoFireBlast(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    if (effect->effectNegated != 0) {
        return 0;
    }
    {
        int copy = Ov002_GetTargetCopy(effect, 0);
        int attack = Card_GetAttack(gOv002_DuelCardRecords[copy].id);

        Ov002_DealEffectDamage(effect, 1 - effect->player, attack);
    }
    return 0;
}
