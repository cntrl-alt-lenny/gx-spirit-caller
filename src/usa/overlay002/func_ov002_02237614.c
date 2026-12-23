#include "../game/ov002_duel.h"

struct node;
struct Node;
struct Ov002Self;
struct Card { u16 id; u16 side:1; u16 kind:5; u16 rest0:10; u16 pad:2; u16 flag:1; u16 rest:13; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int func_ov002_021d6718(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
/* The 0x7f path forwards incoming r1, unused by the one-argument C callee. */
extern int func_ov002_0220e68c(struct Card *self, int unused);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
int func_ov002_02237614(struct Card *self, int arg1) {
    int pair, side, kind;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (!self->flag && func_ov002_0223de48((struct Node *)self, 0, 0)) {
            pair = func_ov002_0223dda4((struct node *)self, 0);
            side = (u8)pair;
            kind = (u8)((u16)pair >> 8);
            if (data_ov002_022cf08c.players[side & 1].slots[kind].active != 0 &&
                data_ov002_022cf08c.players[side & 1].slots[kind].value == 0)
                func_ov002_021d6718((struct Ov002Self *)self, side, kind, 0, 1);
        }
        return 0x7f;
    case 0x7f:
        return func_ov002_0220e68c(self, arg1);
    default:
        return 0;
    }
}
