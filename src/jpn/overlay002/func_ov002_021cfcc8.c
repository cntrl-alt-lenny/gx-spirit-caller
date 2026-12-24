#include "../game/ov002_duel.h"

typedef struct { u16 f0, f2, f4; char pad[0x806]; int f80c, f810; } Ctx;
extern Ctx data_ov002_022ce870;

extern int Ov002_FindCard(int val);
extern int Ov002_GetCardWordByCopy(int unused0);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void func_ov002_021cfcc8(void) {
    int flag = (data_ov002_022ce870.f0 & 0x8000) != 0;
    int f2;
    int f4;
    f4 = data_ov002_022ce870.f4;
    f2 = data_ov002_022ce870.f2;
    int result = Ov002_FindCard(f4);
    int hi = 0;
    switch (data_ov002_022ce870.f810) {
    case 0:
        if (f2 == 11 || f2 >= 16) {
            data_ov002_022ce870.f80c = 0;
            return;
        }
        if (flag == (result & 0xff) && f2 == (((int)(u16)result >> 8) & 0xff)) {
            hi = (u16)((unsigned int)result >> 16);
        } else if (f2 <= 10) {
            if (data_ov002_022cf08c.players[flag & 1].slots[f2].card.id == 0) {
                data_ov002_022ce870.f80c = 0;
                return;
            }
        }
        if (f2 == 14 && data_ov002_022cf08c.records[f4].id == 0x1571) {
            unsigned int *p = (unsigned int *)Ov002_GetCardWordByCopy(f4);
            *p &= ~0x20000;
        }
        func_ov002_0229acd0(0x21, flag, f2, hi);
        data_ov002_022ce870.f810++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x21) == 0)
            data_ov002_022ce870.f80c = 0;
        break;
    }
}
