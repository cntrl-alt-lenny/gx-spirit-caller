#include "game/ov002_ai.h"

extern char data_ov002_022cf288[];
extern int func_ov002_021c9e14(int bit0);

int Ov002_AiUsesAncientGearFactory(Ov002Effect *effect) {
    unsigned int flags = *(unsigned int *)(data_ov002_022cf288 + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    if ((flags >> 17) & 1) {
        return 0;
    }
    return func_ov002_021c9e14(effect->player) != 0;
}
