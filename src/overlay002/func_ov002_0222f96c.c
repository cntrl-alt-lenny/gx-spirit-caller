#include "game/ov002_duel.h"

struct Node;
struct node;
struct Ov002Self { u16 id; u16 side:1; u16 rest:15; };

extern int func_ov002_0223df38(struct Node *self, int idx, int *out);
extern u16 func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_0225764c(int arg0, int arg1, int arg2);
extern int func_ov002_021d5a08(struct Ov002Self *arg0, int arg1, int arg2, int arg3, u16 arg4, u16 arg5);
extern int func_ov002_021c8940(int player, int slot);
int func_ov002_0222f96c(struct Ov002Self *self) {
    int side, i, slot;
    int pair;
    Ov002Player *p;
    if (func_ov002_0223df38((struct Node *)self, 0, 0) != 0) {
        pair = func_ov002_0223de94((struct node *)self, 0);
        side = (u8)pair;
        slot = (u8)((int)(u16)pair >> 8);
        if (func_ov002_0225764c((int)self, side, slot) != 0) {
            func_ov002_021d5a08(self, side, slot, self->id, 2, 1);
            for (i = 0; i <= 4; i++) {
                if (i != slot) {
                    p = &data_ov002_022cf16c.players[self->side & 1];
                    if (p->slots[i].card.id != 0 && p->slots[i].active != 0 && p->slots[i].value == 0) {
                        if (func_ov002_021c8940(self->side, i) == 0x12) {
                            func_ov002_021d5a08(self, self->side, i, self->id, 2, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}
