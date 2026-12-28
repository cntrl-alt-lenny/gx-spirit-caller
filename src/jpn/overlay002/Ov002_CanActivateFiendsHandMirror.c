#include "../game/ov002_effect_steps.h"

/* Is the only target a Spell or Trap on the field, or a Trap Monster? */
extern int Ov002_TargetsOneSpellOrTrap(Ov002Effect *effect);
extern unsigned int Card_GetType(int id);
extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);

/* Reply to an opposing Spell that targets one Spell or Trap, if another one could be its target.
 * This card counts as face up during the search. */
int Ov002_CanActivateFiendsHandMirror(Ov002Effect *effect, Ov002Effect *previous) {
    int player, slot;
    u16 savedFaceUp;

    if (!previous) {
        return 0;
    }
    if (Ov002_TargetsOneSpellOrTrap(previous) &&
            1 - effect->player == (previous->player ^ previous->swapPlayer) &&
            Card_GetType(previous->id) == CARD_TYPE_SPELL && previous->category == 0) {
        savedFaceUp = SLOT(effect->player, effect->slot).faceUp;
        SLOT(effect->player, effect->slot).faceUp = 1;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= FIELD_SLOT; slot++) {
                if (slot < MONSTER_SLOTS && !Ov002_IsTrapMonster(player, slot)) {
                    continue;
                }
                if (Ov002_CanTargetSlot(effect, player, slot) &&
                        Ov002_IsAlternateEffectTarget(previous, player, slot)) {
                    SLOT(effect->player, effect->slot).faceUp = savedFaceUp;
                    return 1;
                }
            }
        }
        SLOT(effect->player, effect->slot).faceUp = savedFaceUp;
    }
    return 0;
}
