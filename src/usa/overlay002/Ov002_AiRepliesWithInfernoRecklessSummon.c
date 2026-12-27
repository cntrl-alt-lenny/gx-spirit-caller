#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern char data_ov002_022d0170[];
extern int func_0202eeb4(int card);

int Ov002_AiRepliesWithInfernoRecklessSummon(Ov002Effect *effect) {
    int id = ((Ov002CardRecord *)(data_ov002_022d0170 + (((unsigned int)effect->value << 23) >>
            21)))->id;
    if (func_0202eeb4(id) != 0) {
        return 1;
    }
    switch (id) {
    case PROTO_CYBER_DRAGON:
        return 1;
    default:
        return 0;
    }
}
