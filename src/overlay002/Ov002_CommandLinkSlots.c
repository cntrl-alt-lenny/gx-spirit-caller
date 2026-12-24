#include "game/ov002_duel.h"

typedef struct { u16 f0, f2, f4, f6; char pad[0x804]; int f80c, f810; } Ctx;
extern Ctx data_ov002_022ce950;

extern void func_ov002_021b1f20(int a0, int a1, int a2, int a3, int a4);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandLinkSlots(void) {
    int a = data_ov002_022ce950.f2 & 1;
    int b = data_ov002_022ce950.f2 >> 8;
    int c = data_ov002_022ce950.f4 & 1;
    int d = data_ov002_022ce950.f4 >> 8;
    int e = data_ov002_022ce950.f6;
    if (data_ov002_022ce950.f810 == 0) {
        Ov002Player *player = &data_ov002_022cf16c.players[a & 1];
        data_ov002_022ce950.f810++;
        Ov002CardWord *card = &player->slots[b].card;
        func_ov002_0229ade0(0x22, (u16)((u8)a | ((u8)b << 8)), (u16)((u8)c | ((u8)d << 8)), card->index * 2 + card->player);
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x22) != 0) return;
    func_ov002_021b1f20(c, d, e, data_ov002_022ce950.f2, 0);
    func_ov002_0229ade0(0x24, 0, 0, 0);
    data_ov002_022ce950.f80c = 0;
}
