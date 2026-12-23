#include "game/ov002_duel.h"

extern unsigned short data_ov002_022cb9a8[];

int func_ov002_022818a4(int player)
{
    Ov002Player *s = &data_ov002_022cf16c.players[player & 1];
    unsigned int i = 0;
    unsigned int count = s->handCount;
    unsigned int j;

    for (; i < 0x19; i++) {
        for (j = 0; j < count; j++) {
            if (data_ov002_022cb9a8[i] == s->hand[j].id) {
                return j;
            }
        }
    }
    return -1;
}
