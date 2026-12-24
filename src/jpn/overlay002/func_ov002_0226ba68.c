#include "../game/ov002_duel.h"

extern int  Card_IsMonster(int a);
int func_ov002_0226ba68(int arg0, int arg1, int arg2) {
    int v;
    if (arg0 == data_ov002_022cf08c.requestPlayer)
        goto zero;
    if (arg1 != 0xb)
        goto zero;
    v = data_ov002_022cf08c.players[arg0 & 1].hand[arg2].id;
    if (Card_IsMonster(v)) {
        return 0x800;
    }
zero:
    return 0;
}
