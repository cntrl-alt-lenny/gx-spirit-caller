#include "../game/ov002_mini_monster.h"

int Ov002_CompareMiniMonsterIds(const void *left, const void *right) {
    const short *leftId = left;
    const short *rightId = right;

    return *leftId - *rightId;
}
