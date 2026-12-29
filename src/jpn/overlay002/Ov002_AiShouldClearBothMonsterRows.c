#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiShouldClearBothMonsterRows(Ov002Effect *effect) {
    unsigned int side = effect->player;

    if ((gOv002_Duel.players[side & 1].slots[PLAYER_EFFECTS].flags >> 17) &
            1) {
        return 0;
    }
    if (Ov002_CountFittingSlotsOf(effect, 1 - side) == 0) {
        return 0;
    }
    if (Ov002_AiAtRiskOfLethalAttack(effect->player) != 0) {
        return 1;
    }
    if (Ov002_CountMonsters(effect->player) == 0) {
        if (Ov002_CountMonsters(1 - effect->player) >= 2) {
            return 1;
        }
    }
    return Ov002_AiCompareBoards(effect->player) < -2;
}
