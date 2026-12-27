#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersByPosition(unsigned int side, unsigned int id);

int Ov002_AiOpponentHasDefenseMonster(Ov002Effect *effect) {
    return Ov002_CountMonstersByPosition(1 - effect->player, 1) != 0;
}
