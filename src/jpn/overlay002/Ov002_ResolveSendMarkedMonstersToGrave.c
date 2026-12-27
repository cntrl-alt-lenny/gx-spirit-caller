#include "../game/ov002_duel.h"

struct Node {
    unsigned short id;
    unsigned short side:1;
    unsigned short index:5;
    unsigned short :10;
    unsigned short :2;
    unsigned short blocked:1;
    unsigned short :3;
    unsigned short value:9;
    unsigned short :1;
};


extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SendSlotToGrave(int a, int b, int c);
int Ov002_ResolveSendMarkedMonstersToGrave(int arg) {


    struct Node *self = (struct Node *)arg;
    Ov002Slot *slot;
    int i, side, j;
    if (self->blocked) return 0;

    slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->index];
    if (self->value != slot->card.index * 2 + slot->card.player) return 0;
    i = 0;
    do {
        side = data_ov002_022cf08c.turnPlayer ^ i;
        j = 0;
        do {
            if (Ov002_SlotHasEffect(side, j, 0x12ea))
                Ov002_SendSlotToGrave(arg, side, j);
            j++;
        } while (j < 5);
        i++;
    } while (i < 2);
    return 0;
}
