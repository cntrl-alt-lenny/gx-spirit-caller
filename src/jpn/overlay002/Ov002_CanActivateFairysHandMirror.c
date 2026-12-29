#include "../game/ov002_chain.h"
#include "../game/ov002_choose_targets.h"

extern u32 Card_GetType(int id);

/* Reply to an opposing Spell that targets one monster, if another monster could be its target. */
int Ov002_CanActivateFairysHandMirror(Ov002Effect *effect, Ov002Effect *previous) {
    int player, slot;

    if (previous == 0) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    if (Ov002_TargetsOneMonsterSlot(previous) != 0 &&
            1 - effect->player == (previous->player ^ previous->swapPlayer)) {
        if (Card_GetType(previous->id) == CARD_TYPE_SPELL) {
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                    if (Ov002_CanTargetSlot(effect, player, slot) != 0 &&
                            Ov002_IsAlternateEffectTarget(previous, player, slot) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
