#include "game/ov002_duel.h"

typedef struct {
    char pad0[2];
    u16 half;
    char pad1[0x808];
    int value;
} DuelAux;

extern DuelAux data_ov002_022ce950;
void func_ov002_021cb174(void)
{
    data_ov002_022cf16c.battleStep = 6;
    data_ov002_022cf16c.battleStepState = (data_ov002_022ce950.half & 1) == 0;
    data_ov002_022cf16c.flags |= 1;
    data_ov002_022ce950.value = 0;
}
