#include "game/ov002_duel.h"

struct Entry {
    int side, slot, unused, value;
    char pad[0x1c];
    int busy;
    char tail[8];
};

extern struct Entry gOv002_BattleSides[];

extern int Ov002_ReturnSlotToHand(int a, int b, int c);
int func_ov002_022172f0(int a) {
    struct Entry *entry = &gOv002_BattleSides[data_ov002_022cf16c.turnPlayer];
    if (entry->busy == 0) {
        Ov002CardWord *word = &data_ov002_022cf16c.players[entry->side & 1].slots[entry->slot].card;
        if (entry->value == (word->index * 2 + word->player))
            Ov002_ReturnSlotToHand(a, entry->side, entry->slot);
    }
    return 0;
}
