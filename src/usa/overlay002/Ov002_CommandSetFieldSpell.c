#include "../game/ov002_duel.h"

struct A {
    short pad0;
    unsigned short f2;
    char pad[0x808];
    int f80c;
    int f810;
};
extern struct A data_ov002_022ce870;

extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandSetFieldSpell(void) {
    data_ov002_022cf08c.fieldSpell = data_ov002_022ce870.f2;
    if (data_ov002_022ce870.f810 == 0) {
        data_ov002_022ce870.f810++;
        func_ov002_0229acd0(6, data_ov002_022cf08c.fieldSpell, 0, 0);
        return;
    }
    if (Ov002_IsScreenCommandBusy(6) == 0) {
        func_ov002_0229acd0(0x24, 0, 0, 0);
        data_ov002_022ce870.f80c = 0;
    }
}
