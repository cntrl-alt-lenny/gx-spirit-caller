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


extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021debbc(int a, int b, int c);
int func_ov002_02216bf4(int arg) {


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
            if (func_ov002_021b3dec(side, j, 0x12ea))
                func_ov002_021debbc(arg, side, j);
            j++;
        } while (j < 5);
        i++;
    } while (i < 2);
    return 0;
}
