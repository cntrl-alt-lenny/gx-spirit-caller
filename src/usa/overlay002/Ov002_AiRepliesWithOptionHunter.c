#include "../game/ov002_card_copies.h"
#include "../game/ov002_ai.h"

extern int Card_GetAttack(int id);

int Ov002_AiRepliesWithOptionHunter(Ov002Effect *effect) {
    unsigned event;
    unsigned recordOffset;
    int result;

    event = effect->event;
    if (event != 22) {
        goto ret0;
    }
    recordOffset = (unsigned)(effect->value << 23) >> 21;
    result = Card_GetAttack(((Ov002CardRecord *)((char *)gOv002_DuelCardRecords + recordOffset))->id);
    return (result >= 1500) ? 1 : 0;
ret0:
    return 0;
}
