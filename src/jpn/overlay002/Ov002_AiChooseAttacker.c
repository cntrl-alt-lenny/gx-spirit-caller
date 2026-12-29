#include "../game/ov002_prediction.h"

int Ov002_AiChooseAttacker(int player, int mandatory) {
    Ov002_AiCacheBattleStats(player);
    return Ov002_AiSelectAttack(player, mandatory);
}
