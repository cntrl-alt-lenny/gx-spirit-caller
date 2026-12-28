#include "../game/ov002_ai.h"

extern int Ov002_CountSetSpellTraps(int player);

int Ov002_AiUsesTimidity(Ov002Effect *effect) {
    return Ov002_CountSetSpellTraps(effect->player) >= 2;
}
