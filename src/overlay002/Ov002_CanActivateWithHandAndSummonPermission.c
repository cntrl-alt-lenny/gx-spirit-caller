#include "game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int);
extern char data_ov002_022cf178[];

int Ov002_CanActivateWithHandAndSummonPermission(Ov002Effect *effect, int unusedContext) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return *(int *)(data_ov002_022cf178 + (effect->player & 1) * (int)sizeof(Ov002Player)) != 0;
}
