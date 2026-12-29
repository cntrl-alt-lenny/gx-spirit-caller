#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithCurseOfFiend(Ov002Effect *effect) {
    return Ov002_CountMonsters(effect->player) == 0;
}
