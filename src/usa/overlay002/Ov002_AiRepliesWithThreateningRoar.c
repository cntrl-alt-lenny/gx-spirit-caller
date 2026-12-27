#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersByFaceAndPosition(int side, int, int);

int Ov002_AiRepliesWithThreateningRoar(Ov002Effect *effect) {
    if (effect->event != 3) {
        return 0;
    }
    return Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 0) > 0;
}
