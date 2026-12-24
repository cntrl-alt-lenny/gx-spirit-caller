#include "game/ov002_duel.h"

typedef struct {
    u16 flags;
    u16 f2;
    u16 f4;
    char pad[0x806];
    int f80c;
} State;

extern State data_ov002_022ce950;

extern int func_ov002_0229ade0(int cmd, int a, int b, int c);

void Ov002_CommandSetDuelFlag(void)
{
    u16 f4 = data_ov002_022ce950.f4;
    u16 f2 = data_ov002_022ce950.f2;
    if (f4 != 0) {
        data_ov002_022cf16c.flags = data_ov002_022cf16c.flags | (1 << f2);
    } else {
        data_ov002_022cf16c.flags = data_ov002_022cf16c.flags & ~(1 << f2);
    }
    func_ov002_0229ade0(0x24, 0, 0, 0);
    data_ov002_022ce950.f80c = 0;
}
