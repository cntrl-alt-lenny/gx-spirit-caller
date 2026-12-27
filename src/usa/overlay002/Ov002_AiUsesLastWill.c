#include "../game/ov002_ai.h"

extern char data_ov002_022cf1a8[];

int Ov002_AiUsesLastWill(Ov002Effect *effect) {
    unsigned int flags = *(unsigned int *)(data_ov002_022cf1a8 + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    return (flags >> 25) & 1;
}
