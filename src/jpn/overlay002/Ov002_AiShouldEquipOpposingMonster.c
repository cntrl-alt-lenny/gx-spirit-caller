#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_AiShouldEquipOpposingMonster(Ov002Effect *effect) {
    int target;

    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    target = Ov002_AiPickEquipTarget(effect, 1 - effect->player, -1, 0);
    if (target >= 0 && Ov002_GetSlotAttack(1 - effect->player, target) >= 1300) {
        return 1;
    }
    return 0;
}
