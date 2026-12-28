#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);

int Ov002_AiRepliesWithSkillDrain(Ov002Effect *effect) {
    int result;

    if (TURN.phase == BATTLE_PHASE) {
        result = Ov002_CountMonsters(1 - effect->player);
        return (result > 0) ? 1 : 0;
    }
    result = Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0);
    return (result > 0) ? 1 : 0;
}
