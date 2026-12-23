#include "game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 b : 1;
    u16 pad : 15;
} Obj;

extern int func_ov002_02218068(Obj *o);
extern int func_ov002_021b9ecc(int a, int b);
extern int func_0202eac8(int a);
extern int func_ov002_021b90a8(int a, int b);
extern int func_ov002_021d5a08(Obj *o, int a, int b, int c, int d, int e);

int func_ov002_02237538(Obj *o)
{
    int r = func_ov002_02218068(o);
    int i;
    if (r == 0) {
        for (i = 0; i <= 4; i++) {
            int t = func_ov002_021b9ecc(o->b, i);
            if (t) {
                if (data_ov002_022cf16c.players[o->b & 1].slots[i].active) {
                    if (func_0202eac8(t)) {
                        if (func_ov002_021b90a8(o->b, i)) {
                            func_ov002_021d5a08(o, o->b, i, o->a, 2, 0);
                        }
                    }
                }
            }
        }
    }
    return r;
}
