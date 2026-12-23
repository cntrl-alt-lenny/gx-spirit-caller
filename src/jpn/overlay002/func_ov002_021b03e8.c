#include "../game/ov002_duel.h"

struct T { int a; int b; };

extern struct T data_ov002_022cd65c;
extern int data_ov002_022cd664[];

extern int func_ov002_021b02a8(int player);
int func_ov002_021b03e8(void) {
    int a, b;
    if (data_ov002_022cf08c.linked != 0) {
        if (data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] == 2) return 0;
    }
    a = func_ov002_021b02a8(data_ov002_022cd65c.b);
    b = func_ov002_021b02a8(data_ov002_022cd65c.b ^ 1);
    if (a != 0 || b != 0 || data_ov002_022cf08c.over != 0) {
        data_ov002_022cf08c.players[data_ov002_022cd65c.b & 1].result = a;
        data_ov002_022cf08c.players[(data_ov002_022cd65c.b ^ 1) & 1].result = b;
        if (a != 0 && b == 0) data_ov002_022cf08c.winner = 1;
        else if (a == 0 && b != 0) data_ov002_022cf08c.winner = 2;
        else data_ov002_022cf08c.winner = 3;
        data_ov002_022cf08c.over = 1;
        return 1;
    }
    return 0;
}
