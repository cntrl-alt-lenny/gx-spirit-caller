#include "../game/ov002_duel.h"

struct State { u16 f0, f2, f4, f6; char pad[0x804]; int f80c, f810; };
extern struct State data_ov002_022ce870;

extern int Ov002_IsScreenCommandBusy(int arg);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
void Ov002_CommandShowSummon(void) {
    int flag;
    int slot, kind;
    flag = (data_ov002_022ce870.f0 & 0x8000) ? 1 : 0;
    slot = data_ov002_022ce870.f4;
    kind = data_ov002_022ce870.f6;
    switch (data_ov002_022ce870.f810) {
    case 0:
        data_ov002_022ce870.f810++;
    case 1:
        if (Ov002_IsScreenCommandBusy(-1) != 0) return;
        if (kind == 2) {
            int slotOffset = slot * 0x14;
            int playerOffset = (flag & 1) * 0x868;
            Ov002CardWord *x = &data_ov002_022cf08c.players[flag & 1].slots[slot].card;
            u32 a = data_ov002_022cf08c.players[flag & 1].slots[slot].active;
            u32 b = data_ov002_022cf08c.players[flag & 1].slots[slot].value;
            u16 packed = (flag & 1) | ((slot & 31) << 1) | ((a & 1) << 14) | ((b & 1) << 15);
            func_ov002_0229acd0(0x34, packed, x->index * 2 + x->player, 0);
        } else {
            Ov002CardWord *x = &data_ov002_022cf08c.players[flag & 1].slots[slot].card;
            func_ov002_0229acd0(0x33, flag, slot, x->index * 2 + x->player);
        }
        data_ov002_022ce870.f810++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(kind == 2 ? 0x34 : 0x33) == 0)
            data_ov002_022ce870.f80c = 0;
        break;
    }
}
