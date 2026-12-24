#include "../game/ov002_duel.h"

struct Obj { u16 a; u16 b : 1; u16 pad : 15; };

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_ov002_021c97ac(int a, int b, int c);
extern int func_ov002_021ca4dc(int a);
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, u16 d);
extern void func_ov002_021d86ec(int a);
extern void func_ov002_021e1304();
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern void func_ov002_021e2728(int a);
int func_ov002_02237024(struct Obj *p) {
    int id, n;
    if (data_ov002_022cf08c.players[p->b & 1].deckCount) {
        Ov002CardWord *v = data_ov002_022cf08c.players[p->b & 1].deck;
        id = v->id;
        n = v->index * 2 + v->player;
        if (func_ov002_021c97ac(p->b, 13, 0) == 0) func_ov002_021e2728(p->b);
        func_ov002_021d86ec(p->b);
        if (func_0202b824(id) == 22 && func_0202b86c(id) == 0) {
            func_ov002_021e1304(p->b, 1, 1);
            if (func_ov002_021ca4dc(n)) func_ov002_021e267c(p->b, p->a, 0x21, (u16)n);
        } else {
            func_ov002_021d46ac((u16)((p->b ? 0x8000 : 0) | 0x57), 13, (u16)n, 1);
        }
    }
    return 0;
}
