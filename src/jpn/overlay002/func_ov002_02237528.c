#include "../game/ov002_duel.h"

struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

extern int func_0202e1e0(int a);
extern int func_ov002_021ca4dc(int a);
extern int func_ov002_021df728(struct arg *p, int b, int c);
extern void func_ov002_021e1304();
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();

int func_ov002_02237528(struct arg *p) {
    int i;
    int n;
    func_ov002_021e2a4c(p);
    func_ov002_021e1304(p->b0, 3, 0);
    n = 0;
    for (i = 0; i < (data_ov002_022cf08c.players[p->b0 & 1].deckCount >= 3 ? 3 : data_ov002_022cf08c.players[p->b0 & 1].deckCount); i++) {
        if (func_0202e1e0(data_ov002_022cf08c.players[p->b0 & 1].deck[i].id) == 0) {
            Ov002CardWord *e = &data_ov002_022cf08c.players[p->b0 & 1].deck[i];
            if (func_ov002_021ca4dc(e->index * 2 + e->player) != 0) n++;
        }
    }
    func_ov002_021df728(p, p->b0, n * 1000);
    func_ov002_021e2b6c();
    return 0;
}
