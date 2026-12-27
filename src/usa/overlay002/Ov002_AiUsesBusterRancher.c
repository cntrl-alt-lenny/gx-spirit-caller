#include "../game/ov002_ai.h"

extern int Ov002_AiGetBestMonsterStat(unsigned int viewer, unsigned int player, int skipSlot,
        int useAttack, int useDefence);
extern int Ov002_AiHasOwnEquipTarget(Ov002Effect *effect, Ov002Effect *);

int Ov002_AiUsesBusterRancher(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiGetBestMonsterStat(effect->player, 1 - effect->player, -1, 1, 1) < 2500) {
        return 0;
    }
    return Ov002_AiHasOwnEquipTarget(effect, previous);
}
