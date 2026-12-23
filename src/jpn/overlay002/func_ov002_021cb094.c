#include "../game/ov002_duel.h"

typedef struct {
    char pad0[2];
    u16 half;
    char pad1[0x808];
    int value;
} DuelAux;

extern DuelAux data_ov002_022ce870;
void func_ov002_021cb094(void)
{
    data_ov002_022cf08c.battleStep = 6;
    data_ov002_022cf08c.battleStepState = (data_ov002_022ce870.half & 1) == 0;
    data_ov002_022cf08c.flags |= 1;
    data_ov002_022ce870.value = 0;
}
