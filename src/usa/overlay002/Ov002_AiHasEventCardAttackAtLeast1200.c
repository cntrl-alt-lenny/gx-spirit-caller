#include "../game/ov002_card_copies.h"
#include "../game/ov002_ai.h"

extern int Card_GetAttack(int id);

int Ov002_AiHasEventCardAttackAtLeast1200(Ov002Effect *effect) {
    int recordOffset = (unsigned)(effect->value << 23) >> 21;

    return Card_GetAttack(((Ov002CardRecord *)((char *)gOv002_DuelCardRecords + recordOffset))->id) >= 1200;
}
