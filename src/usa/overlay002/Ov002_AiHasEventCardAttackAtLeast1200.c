#include "../game/ov002_ai.h"

extern char data_ov002_022d0170[];
extern int Card_GetAttack(int id);

int Ov002_AiHasEventCardAttackAtLeast1200(Ov002Effect *effect) {
    int recordOffset = (unsigned)(effect->value << 23) >> 21;

    return Card_GetAttack(((Ov002CardRecord *)(data_ov002_022d0170 + recordOffset))->id) >= 1200;
}
