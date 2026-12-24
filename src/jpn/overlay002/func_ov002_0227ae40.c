#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern void Ov002_ComputeCardStats(int a, int b, int *out);
void func_ov002_0227ae40(int a, int b, int *out) {
    u32 id;
    if (data_ov002_022cf08c.players[a & 1].slots[b].active == 0) {
        id = data_ov002_022cf08c.players[a & 1].slots[b].card.id;
        if ((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 8) & 1) {
            data_ov002_022cf08c.players[a & 1].slots[b].active = 1;
            Ov002_ComputeCardStats(a,b,out);
            data_ov002_022cf08c.players[a & 1].slots[b].active = 0;
            return;
        }
        out[4] = Card_GetLevel(id);
        if (data_ov002_022cf08c.players[(1-a) & 1].lifePoints < 1000 || Ov002_CountActiveCardsOf(a,0x130c,-1)) {
            if (out[4] <= 4) { out[5] = 1300; out[6] = 2000; }
            else { out[5] = 1700; out[6] = 2400; }
        } else {
            if (out[4] <= 4) { out[5] = 1200; out[6] = 1000; }
            else { out[5] = 2100; out[6] = 1800; }
        }
        out[2] = 0; out[1] = 0; out[0] = 0;
    } else {
        Ov002_ComputeCardStats(a,b,out);
    }
}
