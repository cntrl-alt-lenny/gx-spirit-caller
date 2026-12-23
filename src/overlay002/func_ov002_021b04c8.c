#include "game/ov002_duel.h"

struct T { int a; int b; };

extern struct T data_ov002_022cd73c;
extern int data_ov002_022cd744[];

extern int func_ov002_021b0388(int player);
int func_ov002_021b04c8(void) {
    int a, b;
    if (data_ov002_022cf16c.linked != 0) {
        if (data_ov002_022cd744[data_ov002_022cf16c.turnPlayer] == 2) return 0;
    }
    a = func_ov002_021b0388(data_ov002_022cd73c.b);
    b = func_ov002_021b0388(data_ov002_022cd73c.b ^ 1);
    if (a != 0 || b != 0 || data_ov002_022cf16c.over != 0) {
        data_ov002_022cf16c.players[data_ov002_022cd73c.b & 1].result = a;
        data_ov002_022cf16c.players[(data_ov002_022cd73c.b ^ 1) & 1].result = b;
        if (a != 0 && b == 0) data_ov002_022cf16c.winner = 1;
        else if (a == 0 && b != 0) data_ov002_022cf16c.winner = 2;
        else data_ov002_022cf16c.winner = 3;
        data_ov002_022cf16c.over = 1;
        return 1;
    }
    return 0;
}
