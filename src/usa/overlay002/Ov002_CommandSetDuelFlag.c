#include "../game/ov002_duel.h"

typedef struct {
    u16 flags;
    u16 f2;
    u16 f4;
    char pad[0x806];
    int f80c;
} State;

extern State data_ov002_022ce870;

extern int func_ov002_0229acd0(int cmd, int a, int b, int c);

void Ov002_CommandSetDuelFlag(void)
{
    u16 f4 = data_ov002_022ce870.f4;
    u16 f2 = data_ov002_022ce870.f2;
    if (f4 != 0) {
        data_ov002_022cf08c.flags = data_ov002_022cf08c.flags | (1 << f2);
    } else {
        data_ov002_022cf08c.flags = data_ov002_022cf08c.flags & ~(1 << f2);
    }
    func_ov002_0229acd0(0x24, 0, 0, 0);
    data_ov002_022ce870.f80c = 0;
}
