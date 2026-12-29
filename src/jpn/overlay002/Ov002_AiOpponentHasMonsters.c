#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiOpponentHasMonsters(Ov002Effect *effect) {
    return Ov002_CountMonsters(1 - effect->player) > 0;
}
