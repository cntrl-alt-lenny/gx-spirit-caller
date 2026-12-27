#include "../game/ov002_ai.h"

extern char data_ov002_022cf1a8[];
extern int func_ov002_021c9d34(int bit0);

int Ov002_AiUsesAncientGearFactory(Ov002Effect *effect) {
    unsigned int flags = *(unsigned int *)(data_ov002_022cf1a8 + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    if ((flags >> 17) & 1) {
        return 0;
    }
    return func_ov002_021c9d34(effect->player) != 0;
}
