#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountMonsters(int player);
extern int Ov002_AiGetBestMonsterStat(int viewer, int player, int skipSlot, int useAttack,
        int useDefence);

int Ov002_AiUsesOverpoweringEye(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_AiGetBestMonsterStat(effect->player, effect->player, -1, 1, 0) >= 1000;
}
