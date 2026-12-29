#include "../game/ov002_card_info.h"

int Ov002_CompareCardViewIds(const void *left, const void *right) {
    const short *leftId = left;
    const short *rightId = right;

    return *leftId - *rightId;
}
