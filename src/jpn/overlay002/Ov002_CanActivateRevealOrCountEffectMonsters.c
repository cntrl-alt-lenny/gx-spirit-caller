#include "../game/ov002_effect_steps.h"

extern int Ov002_IsFaceUpEffectMonster(Ov002Effect *unusedEffect, int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);

/* Needs a face-down monster in defence position or a face-up effect monster, on either side. */
int Ov002_CanActivateRevealOrCountEffectMonsters(Ov002Effect *effect) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (SLOT(player, slot).card.id != 0 && SLOT(player, slot).faceUp == 0 &&
                    SLOT(player, slot).battlePosition != 0) {
                return 1;
            }
        }
    }
    return Ov002_CountSlotsWhere(effect, Ov002_IsFaceUpEffectMonster) > 0;
}
