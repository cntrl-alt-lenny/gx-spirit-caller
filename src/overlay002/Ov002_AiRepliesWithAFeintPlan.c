#include "game/ov002_ai.h"
#include "game/ov002_turn.h"
#include "game/ov002_field_counts.h"

int Ov002_AiRepliesWithAFeintPlan(Ov002Effect *effect) {
    int setDefenders;

    if (effect->event != EVENT_TO_BATTLE) {
        return 0;
    }
    setDefenders = Ov002_CountMonstersByFaceAndPosition(effect->player, 0, 1);
    if (setDefenders == 0) {
        return 0;
    }
    if (setDefenders != Ov002_CountMonsters(effect->player)) {
        return 0;
    }
    return Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 0) > 0;
}
