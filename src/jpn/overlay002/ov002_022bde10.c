#include "../game/ov002_summon_view.h"

int Ov002_CompareSummonViewIds(const void *left, const void *right) {
    const short *leftId = left;
    const short *rightId = right;

    return *leftId - *rightId;
}
