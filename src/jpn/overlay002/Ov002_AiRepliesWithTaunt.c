#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiRepliesWithTaunt(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 0;
    }
    return Ov002_CountMonsters(effect->player) > 1;
}
