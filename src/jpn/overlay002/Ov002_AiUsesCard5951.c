#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

int Ov002_AiUsesCard5951(Ov002Effect *effect) {
    int player = effect->player;
    int side = player & 1;
    char *row = (char *)&DUEL + side * (int)sizeof(Ov002Player);
    Ov002CardWord *slot = (Ov002CardWord *)(row + 0xf8);

    if (slot->id != THE_SANCTUARY_IN_THE_SKY) {
        return 0;
    }
    {
        int opponent = (1 - player) & 1;
        int ownLife = *(int *)row;
        int opponentLife = *(int *)((char *)&DUEL + opponent * (int)sizeof(Ov002Player));
        return (ownLife >= opponentLife * 2) ? 1 : 0;
    }
}
