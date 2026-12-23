#include "../game/ov002_duel.h"

extern int data_ov002_022cd65c[];
extern int data_ov002_022cd314[];
extern unsigned short data_ov002_022cd3d8[];
extern unsigned short data_ov002_022cd3ec[];
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021c3be8(int a0);
int func_ov002_021c97ac(int player, int kind, int extra) {
    int sum;
    unsigned short *p;
    switch (kind) {
    case 12: return 0;
    case 13: {
        Ov002CardWord *c = &data_ov002_022cf08c.players[player & 1].deck[extra];
        return func_ov002_021b3ef8(player, 11, 0x12a1, c->index * 2 + c->player) ^ ((data_ov002_022cf08c.flags >> 2) & 1);
    }
    case 14: return 1;
    case 15: {
        int v = data_ov002_022cf08c.players[player & 1].removedValues[extra];
        switch (v & 0xff) {
        case 0x80: return 0;
        case 0x40: return ((v >> 8) & 0xff) >> 1 & 1;
        default: return 1;
        }
    }
    case 11:
        if (player == data_ov002_022cd65c[1] || func_ov002_021c3be8(player)) return 1;
        return 0;
    }
    sum = kind + extra;
    if (sum > 10) {
        if (player == data_ov002_022cd314[0] && kind == data_ov002_022cd314[7]) p = data_ov002_022cd3d8;
        else p = data_ov002_022cd3ec;
        return p[4];
    }
    return data_ov002_022cf08c.players[player & 1].slots[sum].active;
}
