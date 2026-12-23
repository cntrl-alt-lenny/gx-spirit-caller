#include "game/ov002_duel.h"

extern int func_0202df78(int a, int b);
int func_ov002_021bbda8(int player, int id) {
    int side;
    int i;
    int count = 0;
    int masked;
    Ov002CardWord *p;
    Ov002Player *row;
    Ov002Slot *slot;
    for (side = 0; side < 2; side++) {
        slot = data_ov002_022cf16c.players[side & 1].slots;
        for (i = 0; i <= 10; i++, slot++) {
            if (player == slot->card.player) {
                if (func_0202df78(slot->card.id, id)) count++;
            }
        }
    }
    masked = player & 1;
    i = 0;
    if ((unsigned int)i < data_ov002_022cf16c.players[player & 1].graveCount) {
        row = &data_ov002_022cf16c.players[masked];
        p = row->grave;
        do {
            if (func_0202df78(p->id, id)) count++;
            i++;
            p++;
        } while ((unsigned int)i < row->graveCount);
    }
    return count;
}
