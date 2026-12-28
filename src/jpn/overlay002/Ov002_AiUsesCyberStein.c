#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountMonsters(int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);

int Ov002_AiUsesCyberStein(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - effect->player) >= 2) {
        return 0;
    }
    return Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) == 0;
}
