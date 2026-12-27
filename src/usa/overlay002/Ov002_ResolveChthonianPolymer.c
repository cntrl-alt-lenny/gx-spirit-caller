#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 flag0:1;
    u16 field:5;
    u16 :10;
} Card021c1e44;
struct Ov002Self {
    u16 id;
    u16 side:1;
    u16 :15;
    char pad[16];
    unsigned value:9;
    unsigned :23;
};

extern int Ov002_FindCard(int copy);
extern int Ov002_CanChangeControl(int self, int idx, int id);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
extern void Ov002_RequestChangeControl(int player, int slot);
int Ov002_ResolveChthonianPolymer(struct Ov002Self *self) {
    int out = Ov002_FindCard(self->value);
    int p = out & 0xff;
    int i = ((u16)out >> 8) & 0xff;
    if (p != self->side) {
        Ov002Slot *slot = data_ov002_022cf08c.players[p & 1].slots;
        if (slot[i].card.index * 2 + slot[i].card.player == self->value) {
            func_ov002_021d5918(self, p, i, self->id, 5, self->side);
            if (p != self->side && func_ov002_021c1d64((Card021c1e44 *)self, p, i) == 0 && Ov002_CanChangeControl(p, i, self->id) != 0) {
                Ov002_RequestChangeControl(p, i);
            }
        }
    }
    return 0;
}
