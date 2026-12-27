#include "../game/ov002_ai.h"

extern int func_ov002_02280ce4(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_GetSlotAttack(int, int);

int Ov002_AiHasEquipTargetWith1300Attack(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int slot = func_ov002_02280ce4(effect, effect->player, -1, 0);

    if (slot >= 0) {
        if (Ov002_GetSlotAttack(effect->player, slot) >= 1300) {
            return 1;
        }
    }
    return 0;
}
