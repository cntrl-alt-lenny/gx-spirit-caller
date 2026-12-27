#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern char data_ov002_022cf098[];
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int Ov002_AiShouldUseHandCard(int player) {
    if (*(unsigned int *)((char *)data_ov002_022cf098 + (player & 1) * 0x868) > 6) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(player, SLIFER_THE_SKY_DRAGON, -1) == 0) {
        return 1;
    }
    return 0;
}
