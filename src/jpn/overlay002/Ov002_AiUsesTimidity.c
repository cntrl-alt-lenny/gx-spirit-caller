#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesTimidity(Ov002Effect *effect) {
    return Ov002_CountSetSpellTraps(effect->player) >= 2;
}
