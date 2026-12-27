#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char data_ov002_022cf0c2[];

int Ov002_CanActivateAgainstFaceDownDefender(void) {
    int idx;
    int stride;

    if (BATTLE.direct != 0) {
        return 0;
    }
    idx = (BATTLE.other & 1) * 0x868;
    stride = BATTLE.otherSlot * 20;
    if (*(unsigned short *)(data_ov002_022cf0c4 + idx + stride) != 0) {
        return 0;
    }
    return *(unsigned short *)(data_ov002_022cf0c2 + idx + stride) != 0;
}
