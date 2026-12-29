#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithSkillDrain(Ov002Effect *effect) {
    int result;

    if (TURN.phase == BATTLE_PHASE) {
        result = Ov002_CountMonsters(1 - effect->player);
        return (result > 0) ? 1 : 0;
    }
    result = Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0);
    return (result > 0) ? 1 : 0;
}
