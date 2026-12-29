#include "../game/ov002_field.h"

int Ov002_CompareFieldSpellIds(const void *left, const void *right) {
    const short *leftId = left;
    const short *rightId = right;

    return *leftId - *rightId;
}
