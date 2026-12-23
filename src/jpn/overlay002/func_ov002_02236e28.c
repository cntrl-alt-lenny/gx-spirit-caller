#include "../game/ov002_duel.h"

struct Arg {
    u16 id;
    u16 side:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
    u16 pad:6; u16 number:9; u16 top:1;
};
struct Node;
struct node;

extern int func_0202e2a4(int unused0);
extern int func_ov002_021c1008(int side, int index, int mode);
extern int func_ov002_021de588(struct Arg *arg, int side, int index, int flags);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);

int func_ov002_02236e28(struct Arg *self) {
    int side, slot;
    int number, a, b;
    int pair;
    if (self->mode == 3) {
        if (self->number != data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.index * 2 +
                            data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.player) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[self->slot].active == 0) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[self->slot].value != 0) return 0;
        if (func_ov002_0223de48((struct Node *)self, 0, 0)) {
            pair = func_ov002_0223dda4((struct node *)self, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (func_ov002_02257564((int)self, side, slot)) {
                number = data_ov002_022cf08c.players[side & 1].slots[slot].card.index * 2 +
                         data_ov002_022cf08c.players[side & 1].slots[slot].card.player;
                if (!func_ov002_021de588(self, side, slot, 0x2000)) return 0;
                if (!func_0202e2a4(data_ov002_022cf08c.players[side & 1].slots[slot].card.id)) {
                    a = data_ov002_022cf08c.players[side & 1].slots[slot].value;
                    b = data_ov002_022cf08c.players[side & 1].slots[slot].active;
                    func_ov002_021e267c(self->side, self->id, 0x41,
                        (u16)((number << 3) + (func_ov002_021c1008(side, slot, 1) << 2) + (a << 1) + b));
                    func_ov002_021e267c(self->side, self->id, 2, 0);
                }
            }
        }
        return 0;
    }
    return 0;
}
