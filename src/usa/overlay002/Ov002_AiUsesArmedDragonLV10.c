#include "../game/ov002_ai.h"

extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, unsigned int player,
        unsigned int);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, unsigned int player);

int Ov002_AiUsesArmedDragonLV10(Ov002Effect *effect) {
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 1;
}
