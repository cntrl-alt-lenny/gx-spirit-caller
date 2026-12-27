#include "../game/ov002_ai.h"

extern int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect);
extern int Ov002_CountMonstersByFaceAndPosition(unsigned int side, int one1, int one2);

int Ov002_AiRepliesWithZeroGravity(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect) != 0) {
        if (Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 1) != 0) {
            return 1;
        }
    }
    return 0;
}
