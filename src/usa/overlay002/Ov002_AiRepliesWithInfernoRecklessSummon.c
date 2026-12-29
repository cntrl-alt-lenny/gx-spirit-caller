#include "../game/ov002_card_copies.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Card_IsBatteryman(int card);

int Ov002_AiRepliesWithInfernoRecklessSummon(Ov002Effect *effect) {
    int id = ((Ov002CardRecord *)((char *)gOv002_DuelCardRecords + (((unsigned int)effect->value << 23) >>
            21)))->id;
    if (Card_IsBatteryman(id) != 0) {
        return 1;
    }
    switch (id) {
    case PROTO_CYBER_DRAGON:
        return 1;
    default:
        return 0;
    }
}
