#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_TargetsOneMonsterSlot(Ov002Effect *effect);
extern int Card_IsMonster(int id);
extern int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);

/* Returns 2 when an opposing Spell or Trap targets one monster of this side and could target
 * another, 1 for an opposing attack on a monster of this side, 0 otherwise. For the attack no other
 * target is looked for here. */
int Ov002_CanActivateRedirectAttackOrEffect(Ov002Effect *effect, Ov002Effect *previous) {
    int i;
    int target;
    u8 slot;

    if (previous && Ov002_TargetsOneMonsterSlot(previous) &&
            effect->player != (previous->player ^ previous->swapPlayer) &&
            !Card_IsMonster(previous->id) &&
            (u8)Ov002_GetTargetSlot(previous, 0) == effect->player) {
        target = Ov002_GetTargetSlot(previous, 0);
        slot = (u16)target >> 8;
        if (slot <= LAST_MONSTER_SLOT) {
            for (i = 0; i < MONSTER_SLOTS; i++) {
                if (Ov002_CanTargetSlot(effect, effect->player, i)) {
                    if (Ov002_IsAlternateEffectTarget(previous, effect->player, i)) return 2;
                }
            }
        }
    }
    if (effect->event == EVENT_ATTACK && BATTLE.direct == 0 && BATTLE.player != effect->player &&
            BATTLE.other == effect->player) {
        return 1;
    }
    return 0;
}
