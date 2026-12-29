#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"

enum { ASK_THREE = 30 };

int Ov002_ChooseThreeSummonTributes(void) {
    if (SUMMON.phase == 0) {
        SUMMON.phase = ASK_THREE;
    }
    return Ov002_ChooseSummonTributes();
}
