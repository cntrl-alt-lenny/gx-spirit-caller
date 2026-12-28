#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_CanStillEnterBattlePhase(int player);

int Ov002_AiUsesValkyrionTheMagnaWarrior(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) != 0) {
        if (Ov002_CountMonsters(1 - effect->player) == 0) {
            return 1;
        }
    }
    return 0;
}
