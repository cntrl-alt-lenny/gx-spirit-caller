#include "../game/ov002_field.h"

extern unsigned short data_ov002_022cb8a8[];

int Ov002_AiFindExchangeCard(int opponentPlayer) {
    Ov002Player *opponent = &DUEL.players[opponentPlayer & 1];
    unsigned int priority = 0;
    unsigned int count = opponent->handCount;
    unsigned int index;

    for (; priority < 25; priority++) {
        for (index = 0; index < count; index++) {
            if (data_ov002_022cb8a8[priority] == opponent->hand[index].id) {
                return index;
            }
        }
    }
    return -1;
}
