#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesBusterRancher(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiGetBestMonsterStat(effect->player, 1 - effect->player, -1, 1, 1) < 2500) {
        return 0;
    }
    return Ov002_AiHasOwnEquipTarget(effect, previous);
}
