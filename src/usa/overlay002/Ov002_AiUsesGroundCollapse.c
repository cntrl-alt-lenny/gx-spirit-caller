#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesGroundCollapse(Ov002Effect *effect) {
    return Ov002_CountFreeMonsterZones(1 - effect->player) >= 2;
}
