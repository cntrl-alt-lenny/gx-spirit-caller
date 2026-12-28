#include "../game/ov002_chain.h"

extern int Ov002_TargetsOneMonsterSlot(Ov002Effect *effect);
extern u32 Card_GetType(int id);
extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);

/* Reply to an opposing Spell that targets one monster, if another monster could be its target. */
int Ov002_CanActivateFairysHandMirror(Ov002Effect *effect, Ov002Effect *previous) {
    int player, slot;

    if (previous == 0) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    if (Ov002_TargetsOneMonsterSlot(previous) == 0) {
        goto no;
    }
    if (1 - effect->player != (previous->player ^ previous->swapPlayer)) {
        goto no;
    }
    if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
        goto no;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov002_CanTargetSlot(effect, player, slot) != 0) {
                if (Ov002_IsAlternateEffectTarget(previous, player, slot) != 0) {
                    return 1;
                }
            }
        }
    }
no:
    return 0;
}
