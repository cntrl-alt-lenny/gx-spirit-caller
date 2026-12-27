#include "../game/ov002_summon.h"

enum { ASK_THREE = 30 };

extern int Ov002_ChooseSummonTributes(void);

int Ov002_ChooseThreeSummonTributes(void) {
    if (SUMMON.phase == 0) {
        SUMMON.phase = ASK_THREE;
    }
    return Ov002_ChooseSummonTributes();
}
