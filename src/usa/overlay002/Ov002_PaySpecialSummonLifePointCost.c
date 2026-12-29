#include "../game/ov002_summon.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_summon_materials.h"

int Ov002_PaySpecialSummonLifePointCost(void) {
    if (SUMMON.specialSummon) {
        Ov002_QueueLoseLifePointsAsCost(SUMMON.player, 500);
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
