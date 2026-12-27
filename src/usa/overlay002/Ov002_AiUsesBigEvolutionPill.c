#include "../game/ov002_ai.h"

extern char data_ov002_022cf1a8[];
extern int Ov002_CountInHandAtOrAboveLevel(int bit0, int);

int Ov002_AiUsesBigEvolutionPill(Ov002Effect *effect) {
    unsigned int flags = *(unsigned int *)(data_ov002_022cf1a8 + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    if ((flags >> 17) & 1) {
        return 0;
    }
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) != 0;
}
