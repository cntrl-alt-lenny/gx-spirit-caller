#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithZeroGravity(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect) != 0) {
        if (Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 1) != 0) {
            return 1;
        }
    }
    return 0;
}
