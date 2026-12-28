#include "../game/ov002_ai.h"

extern int Ov002_AiHasDiscardCandidate(int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);
extern int Ov002_CountMonsters(int player);

int Ov002_AiRepliesWithNonAggressionArea(Ov002Effect *effect) {
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 0;
    }
    return Ov002_CountMonsters(1 - effect->player) < 2;
}
