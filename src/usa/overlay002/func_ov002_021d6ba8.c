#include "../game/ov002_duel.h"

struct Ov002Self { unsigned short f0; unsigned short b0 : 1; };
typedef struct { unsigned short f0; unsigned short flag0 : 1; unsigned short field : 5; unsigned short : 10; } Card021c1e44;

extern int func_0202e2a4(int unused0);
extern int func_ov002_021c9ccc(int player);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern void func_ov002_021d630c(struct Ov002Self *self, int arg1, int arg2, int arg3);
extern int func_ov002_021d6718(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
void func_ov002_021d6ba8(struct Ov002Self *self, int player, int idx) {
    int flag = func_0202e2a4(data_ov002_022cf08c.players[player & 1].slots[idx].card.id) == 0;
    if (func_ov002_021c9ccc(self->b0) == 0) return;
    if (func_ov002_021c1d64((Card021c1e44 *)self, player, idx) != 0) return;
    if (flag && data_ov002_022cf08c.players[player & 1].slots[idx].active != 0) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value != 0) {
            func_ov002_021d630c(self, player, idx, 0);
        } else {
            func_ov002_021d6718(self, player, idx, 1, 0);
        }
    } else {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value == 0)
            func_ov002_021d6718(self, player, idx, 0, 0);
    }
}
