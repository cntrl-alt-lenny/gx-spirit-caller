#include "../game/ov002_ai.h"

extern char gOv002_Duel_PlayerFlags[];

int Ov002_AiUsesLastWill(Ov002Effect *effect) {
    unsigned int flags = *(unsigned int *)(gOv002_Duel_PlayerFlags + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    return (flags >> 25) & 1;
}
