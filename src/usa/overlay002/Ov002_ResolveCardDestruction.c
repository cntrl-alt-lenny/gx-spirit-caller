#include "../game/ov002_duel.h"

struct Obj {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short a : 2;
    unsigned short skip : 1;
    unsigned short b : 13;
    unsigned short f6;
    unsigned short counts[2];
};
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_DiscardHandCard(void *arg0, int arg1, int arg2);
extern int Ov002_DrawCards(int a, int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveCardDestruction(struct Obj *p) {
    int i, j, side;
    int state;
    if (p->skip) return 0;
    switch (state = data_ov002_022ce1a8.state) {
    case 0x80:
        for (i = 0; i < 2; i++) {
            side = data_ov002_022cf08c.turnPlayer ^ i;
            p->counts[side] = data_ov002_022cf08c.players[side & 1].handCount;
            for (j = data_ov002_022cf08c.players[side & 1].handCount - 1; j >= 0; j--) {
                Ov002_DiscardHandCard((void *)side, j, p->side != side ? 1 : 0);
            }
        }
        return 0x7f;
    case 0x7f:
        func_ov002_021e2a4c();
        Ov002_DrawCards(data_ov002_022cf08c.turnPlayer, p->counts[data_ov002_022cf08c.turnPlayer]);
        return 0x7e;
    case 0x7e:
        side = 1 - data_ov002_022cf08c.turnPlayer;
        Ov002_DrawCards(side, p->counts[side]);
        func_ov002_021e2b6c();
        return 0x7d;
    }
    return 0;
}
