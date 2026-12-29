#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiOpponentHasDefenseMonster(Ov002Effect *effect) {
    return Ov002_CountMonstersByPosition(1 - effect->player, 1) != 0;
}
