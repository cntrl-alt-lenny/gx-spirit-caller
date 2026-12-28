#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern int Ov002_FitsSlotOpposingFaceUpMonsterTarget(Ov002Effect *effect, int player, int slot);

/* When targets[2] holds 2, control of the monster must also be able to change. */
int Ov002_FitsSlotEnemyController(Ov002Effect *effect, int player, int slot) {
    if (effect->targets[2] == 2) {
        if (Ov002_CanChangeControl(player, slot, effect->id) == 0) {
            return 0;
        }
        if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
            return 0;
        }
    }
    return Ov002_FitsSlotOpposingFaceUpMonsterTarget(effect, player, slot);
}
