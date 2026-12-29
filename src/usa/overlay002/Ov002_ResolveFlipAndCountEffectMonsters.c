#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"

/* Flip all face-down monsters in defence position. The effect monsters among them and those that
 * were already face up set the damage of Ceasefire or the gain of The Spell Absorbing Life. Only
 * the count of those already face up skips slots with flag bit 2. */
int Ov002_ResolveFlipAndCountEffectMonsters(Ov002Effect *effect) {
    int i, player, slot, count;

    count = Ov002_CountSlotsWhere(effect, Ov002_IsFaceUpEffectMonster);
    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (SLOT(player, slot).card.id && SLOT(player, slot).faceUp == 0 &&
                    SLOT(player, slot).battlePosition != 0) {
                Ov002_FlipCardByEffect(effect, player, slot, 2);
                if (Ov002_IsEffectMonsterInSlot(player, slot)) {
                    count++;
                }
            }
        }
    }
    switch (effect->id) {
    case CEASEFIRE:
        Ov002_DealEffectDamage(effect, 1 - effect->player, count * 500);
        break;
    case THE_SPELL_ABSORBING_LIFE:
        Ov002_QueueGainLifePoints(effect->player, count * 400);
        break;
    }
    return 0;
}
