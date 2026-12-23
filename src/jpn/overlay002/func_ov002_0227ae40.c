#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_ov002_021bad9c(int player, int code, int arg);
extern void func_ov002_021c4bbc(int a, int b, int *out);
void func_ov002_0227ae40(int a, int b, int *out) {
    u32 id;
    if (data_ov002_022cf08c.players[a & 1].slots[b].active == 0) {
        id = data_ov002_022cf08c.players[a & 1].slots[b].card.id;
        if ((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 8) & 1) {
            data_ov002_022cf08c.players[a & 1].slots[b].active = 1;
            func_ov002_021c4bbc(a,b,out);
            data_ov002_022cf08c.players[a & 1].slots[b].active = 0;
            return;
        }
        out[4] = func_0202b854(id);
        if (data_ov002_022cf08c.players[(1-a) & 1].lifePoints < 1000 || func_ov002_021bad9c(a,0x130c,-1)) {
            if (out[4] <= 4) { out[5] = 1300; out[6] = 2000; }
            else { out[5] = 1700; out[6] = 2400; }
        } else {
            if (out[4] <= 4) { out[5] = 1200; out[6] = 1000; }
            else { out[5] = 2100; out[6] = 1800; }
        }
        out[2] = 0; out[1] = 0; out[0] = 0;
    } else {
        func_ov002_021c4bbc(a,b,out);
    }
}
