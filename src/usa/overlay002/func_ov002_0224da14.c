#include "../game/ov002_duel.h"

extern int func_0202e1e0(int id);
extern int func_02030538(int id);
extern void func_ov002_02253370(int player, int kind, int index);

void func_ov002_0224da14(int player) {
    unsigned int i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].deckCount) {
        do {
            int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
            if (func_0202e1e0(id) && !func_02030538(id))
                func_ov002_02253370(player, 0xd, i);
        } while (++i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
