#include "game/ov002_duel.h"

extern int  func_0202e234(int a);
int func_ov002_0226bb58(int arg0, int arg1, int arg2) {
    int v;
    if (arg0 == data_ov002_022cf16c.requestPlayer)
        goto zero;
    if (arg1 != 0xb)
        goto zero;
    v = data_ov002_022cf16c.players[arg0 & 1].hand[arg2].id;
    if (func_0202e234(v)) {
        return 0x800;
    }
zero:
    return 0;
}
