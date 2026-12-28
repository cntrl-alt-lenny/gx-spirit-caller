#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);
extern int Ov002_AiCountPrioritySpellsAndTraps(int player);

int Ov002_AiRepliesWithVolcanicEruption(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    int monsters = Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1);
    int backRow = Ov002_AiCountPrioritySpellsAndTraps(1 - effect->player);

    return (monsters + backRow) != 0;
}
