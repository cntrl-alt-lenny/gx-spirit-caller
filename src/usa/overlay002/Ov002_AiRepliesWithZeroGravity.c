#include "../game/ov002_ai.h"

extern int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect);
extern int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition);

int Ov002_AiRepliesWithZeroGravity(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect) != 0) {
        if (Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 1) != 0) {
            return 1;
        }
    }
    return 0;
}
