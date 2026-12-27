#include "../game/ov002_summon.h"

extern int Ov002_ChooseSummonTributes(void);

int Ov002_PrepareSummonCard6570(void) {
    if (SUMMON.specialSummon) {
        SUMMON.position = SUMMON_ATTACK;
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
