#include "game/ov002_duel.h"

extern int func_0202e234(int id);
extern int func_0203058c(int id);
extern void func_ov002_02253458(int player, int kind, int index);

void func_ov002_0224dafc(int player) {
    unsigned int i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].deckCount) {
        do {
            int id = data_ov002_022cf16c.players[player & 1].deck[i].id;
            if (func_0202e234(id) && !func_0203058c(id))
                func_ov002_02253458(player, 0xd, i);
        } while (++i < data_ov002_022cf16c.players[player & 1].deckCount);
    }
}
