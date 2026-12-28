#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);
extern char gOv002_HandCounts[];

int Ov002_CanActivateWithHandAndSummonPermission(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return *(int *)(gOv002_HandCounts + (effect->player & 1) * (int)sizeof(Ov002Player)) != 0;
}
