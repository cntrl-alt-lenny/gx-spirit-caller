#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithThreateningRoar(Ov002Effect *effect) {
    if (effect->event != 3) {
        return 0;
    }
    return Ov002_CountMonstersByFaceAndPosition(1 - effect->player, 1, 0) > 0;
}
