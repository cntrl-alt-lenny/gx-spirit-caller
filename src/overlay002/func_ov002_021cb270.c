#include "game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 b;
    char pad[0x808];
    int c;
} In;

extern In data_ov002_022ce950;

extern int data_ov002_022cd744[];

extern void Ov002_RecordSlotAttack(int a, int b);
extern int func_ov002_0229ade0(int a, int b, int c, int d);

void func_ov002_021cb270(void)
{
    int r0 = (data_ov002_022ce950.a & 0x8000) ? 1 : 0;
    int r1 = data_ov002_022ce950.b;

    if (data_ov002_022cf16c.linked == 0 || data_ov002_022cd744[data_ov002_022cf16c.turnPlayer] != 2) {
        data_ov002_022cf16c.battleStep = 0xb;
        data_ov002_022cf16c.battleStepState = 0;
    }
    Ov002_RecordSlotAttack(r0, r1);
    data_ov002_022cf16c.flags &= ~2;
    func_ov002_0229ade0(0x24, 0, 0, 0);
    data_ov002_022ce950.c = 0;
}
