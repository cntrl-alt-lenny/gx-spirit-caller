#include "../game/ov002_duel.h"

struct G288 {
    char pad0[0x5cc];
    int f5cc;
    int f5d0;
    char pad1[4];
    int f5d8;
};

extern struct G288 data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

void func_ov002_021e2ae4(void) {
    short s;
    int n;
    if (data_ov002_022ce1a8.f5d8 != 0)
        return;
    if (data_ov002_022cf08c.linked == 0 || data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] != 2) {
        n = data_ov002_022ce1a8.f5cc;
        data_ov002_022ce1a8.f5cc = n + 1;
        if (n == 0)
            data_ov002_022ce1a8.f5d0 = data_ov002_022ce1a8.f5d0 + 1;
    } else {
        s = 2;
        Ov002_SendLinkMessage(10, -1, &s, 2);
    }
}
