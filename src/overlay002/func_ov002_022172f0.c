#include "game/ov002_duel.h"

struct Entry {
    int side, slot, unused, value;
    char pad[0x1c];
    int busy;
    char tail[8];
};

extern struct Entry data_ov002_022cd420[];

extern int func_ov002_021de910(int a, int b, int c);
int func_ov002_022172f0(int a) {
    struct Entry *entry = &data_ov002_022cd420[data_ov002_022cf16c.turnPlayer];
    if (entry->busy == 0) {
        Ov002CardWord *word = &data_ov002_022cf16c.players[entry->side & 1].slots[entry->slot].card;
        if (entry->value == (word->index * 2 + word->player))
            func_ov002_021de910(a, entry->side, entry->slot);
    }
    return 0;
}
