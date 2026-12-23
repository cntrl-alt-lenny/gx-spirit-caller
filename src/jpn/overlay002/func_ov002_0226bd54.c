#include "../game/ov002_duel.h"

extern int func_ov002_02253600(int player, int arg1, int arg2);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_0202df24(int a, int b);
extern int func_0202e1e0(int x);
int func_ov002_0226bd54(int player, int kind, int slot) {
    int r;
    unsigned id;
    if (player == data_ov002_022cf08c.requestPlayer && kind == 0xb) {
        id = data_ov002_022cf08c.players[player & 1].hand[slot].id;
        r = 1;
        switch (data_ov002_022cf08c.replyValues[2]) {
        case 0x135b:
        case 0x137c:
        case 0x1579:
        case 0x17c3:
            r = func_ov002_02253600(player, data_ov002_022cf08c.replyValues[2], slot);
            break;
        case 0x16d3:
            r = func_0202df24(id, data_ov002_022cf08c.requestValues[1]);
            break;
        case 0x15dc:
        case 0x1888:
            r = func_ov002_021b3ef8(player, 0xb, 0x12a1, data_ov002_022cf08c.players[player & 1].hand[slot].index * 2 + data_ov002_022cf08c.players[player & 1].hand[slot].player) == 0;
            break;
        case 0x1a19:
            r = func_0202e1e0(id);
            break;
        }
        if (r != 0) return 0x800;
    }
    return 0;
}
