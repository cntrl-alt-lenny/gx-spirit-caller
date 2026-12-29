#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCard6483(Ov002Effect *effect) {
    if (Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 0, 1) == 0) {
        return 0;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) != 0;
}
