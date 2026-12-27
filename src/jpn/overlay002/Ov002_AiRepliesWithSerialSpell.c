#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern u8 data_ov002_022cf098[];

int Ov002_AiRepliesWithSerialSpell(Ov002Effect *effect, Ov002Effect *previous) {
    u32 opponent;

    if (previous == 0) {
        return 0;
    }
    switch (previous->id) {
    case CARD_DESTRUCTION:
        return 1;
    case DELINQUENT_DUO:
        opponent = (1 - effect->player) & 1;
        return *(u32 *)(data_ov002_022cf098 + opponent * (int)sizeof(Ov002Player)) >= 4;
    default:
        return 0;
    }
}
