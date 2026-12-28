#include "../game/ov002_ai.h"

extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);

int Ov002_AiUsesBigEvolutionPill(Ov002Effect *effect) {
    unsigned int flags = *(unsigned int *)(gOv002_Duel_PlayerFlags + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    if ((flags >> 17) & 1) {
        return 0;
    }
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) != 0;
}
