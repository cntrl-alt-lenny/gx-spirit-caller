#include "../game/ov002_duel.h"

struct G288 {
    char pad0[0x5cc];
    int f5cc;
    int f5d0;
    char pad1[4];
    int f5d8;
};

extern struct G288 gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov002_BeginEventGroupKeepingEvents(void) {
    short s;
    int n;
    if (gOv002_Chain.f5d8 != 0)
        return;
    if (gOv002_Duel.linked == 0 || gOv002_PlayerTypes[gOv002_Duel.turnPlayer] != 2) {
        n = gOv002_Chain.f5cc;
        gOv002_Chain.f5cc = n + 1;
        if (n == 0)
            gOv002_Chain.f5d0 = gOv002_Chain.f5d0 + 1;
    } else {
        s = 2;
        Ov002_SendLinkMessage(10, -1, &s, 2);
    }
}
