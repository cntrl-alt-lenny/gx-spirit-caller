#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiRepliesWithThunderOfRuler(Ov002Effect *effect) {
    if (Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, effect->id) != 0) {
        return 0;
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
