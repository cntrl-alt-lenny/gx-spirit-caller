#include "../game/ov002_ai.h"

extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_AiHasEquipTargetWith1300Attack(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int slot = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);

    if (slot >= 0) {
        if (Ov002_GetSlotAttack(effect->player, slot) >= 1300) {
            return 1;
        }
    }
    return 0;
}
