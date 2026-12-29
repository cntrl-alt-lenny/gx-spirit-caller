#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"

int Ov002_PrepareSummonCard6570(void) {
    if (SUMMON.specialSummon) {
        SUMMON.position = SUMMON_ATTACK;
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
