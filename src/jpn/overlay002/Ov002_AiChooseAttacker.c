#include "../game/ov002_prediction.h"

extern void Ov002_AiCacheBattleStats(int viewer);
extern int Ov002_AiSelectAttack(int player, int mode);

int Ov002_AiChooseAttacker(int player, int mandatory) {
    Ov002_AiCacheBattleStats(player);
    return Ov002_AiSelectAttack(player, mandatory);
}
