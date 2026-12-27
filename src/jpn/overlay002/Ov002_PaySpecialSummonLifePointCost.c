#include "../game/ov002_summon.h"

extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
extern int Ov002_ChooseSummonTributes(void);

int Ov002_PaySpecialSummonLifePointCost(void) {
    if (SUMMON.specialSummon) {
        Ov002_QueueLoseLifePointsAsCost(SUMMON.player, 500);
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
