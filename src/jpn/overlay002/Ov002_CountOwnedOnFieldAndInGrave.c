#include "../game/ov002_duel.h"

extern int Card_HasSameName(int first, int second);
int Ov002_CountOwnedOnFieldAndInGrave(int player, int id) {
    int side;
    int i;
    int count = 0;
    int masked;
    Ov002CardWord *p;
    Ov002Player *row;
    Ov002Slot *slot;
    for (side = 0; side < 2; side++) {
        slot = data_ov002_022cf08c.players[side & 1].slots;
        for (i = 0; i <= 10; i++, slot++) {
            if (player == slot->card.player) {
                if (Card_HasSameName(slot->card.id, id)) count++;
            }
        }
    }
    masked = player & 1;
    i = 0;
    if ((unsigned int)i < data_ov002_022cf08c.players[player & 1].graveCount) {
        row = &data_ov002_022cf08c.players[masked];
        p = row->grave;
        do {
            if (Card_HasSameName(p->id, id)) count++;
            i++;
            p++;
        } while ((unsigned int)i < row->graveCount);
    }
    return count;
}
