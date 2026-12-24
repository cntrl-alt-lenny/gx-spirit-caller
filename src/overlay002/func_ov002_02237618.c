#include "game/ov002_duel.h"

struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

extern int func_0202e234(int a);
extern int func_ov002_021ca5bc(int a);
extern int func_ov002_021df818(struct arg *p, int b, int c);
extern void func_ov002_021e13f4();
extern void func_ov002_021e2b3c();
extern void func_ov002_021e2c5c();

int func_ov002_02237618(struct arg *p) {
    int i;
    int n;
    func_ov002_021e2b3c(p);
    func_ov002_021e13f4(p->b0, 3, 0);
    n = 0;
    for (i = 0; i < (data_ov002_022cf16c.players[p->b0 & 1].deckCount >= 3 ? 3 : data_ov002_022cf16c.players[p->b0 & 1].deckCount); i++) {
        if (func_0202e234(data_ov002_022cf16c.players[p->b0 & 1].deck[i].id) == 0) {
            Ov002CardWord *e = &data_ov002_022cf16c.players[p->b0 & 1].deck[i];
            if (func_ov002_021ca5bc(e->index * 2 + e->player) != 0) n++;
        }
    }
    func_ov002_021df818(p, p->b0, n * 1000);
    func_ov002_021e2c5c();
    return 0;
}
