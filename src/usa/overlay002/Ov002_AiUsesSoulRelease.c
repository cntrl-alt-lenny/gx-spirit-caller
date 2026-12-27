#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int data_ov002_022cf0a0[];
extern int Ov002_CountSlotMatches(int self, int);
extern int Ov002_CountInHand(int, int);

int Ov002_AiUsesSoulRelease(Ov002Effect *effect) {
    int player = effect->player;
    int offset;

    if (*(unsigned *)((char *)data_ov002_022cf0a0 + ((1 - player) & 1) *
            (int)sizeof(Ov002Player)) >= 5) {
        return 1;
    }
    if (Ov002_CountInHand(player, EXCHANGE_OF_THE_SPIRIT) != 0 ||
            Ov002_CountSlotMatches(effect->player,
            EXCHANGE_OF_THE_SPIRIT) != 0) {
        offset = (effect->player & 1) * (int)sizeof(Ov002Player);
        if (*(int *)((char *)&DUEL + offset) > 1000) {
            if (*(unsigned *)((char *)data_ov002_022cf0a0 + offset) >= 15) {
                return 1;
            }
        }
    }
    return 0;
}
