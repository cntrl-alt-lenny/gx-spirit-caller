#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition);
extern int Ov002_CountMonsters(int player);

int Ov002_AiRepliesWithAFeintPlan(Ov002Effect *effect) {
    int setDefenders;

    if (effect->event != 3) {
        return 0;
    }
    setDefenders = Ov002_CountMonstersByFaceAndPosition(effect->player, 0, 1);
    if (setDefenders == 0) {
        return 0;
    }
    if (setDefenders != Ov002_CountMonsters(effect->player)) {
        return 0;
    }
    return Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 0) > 0;
}
