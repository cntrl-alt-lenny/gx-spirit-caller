/* Counts one level up (33 callers); at the first level f1492 and f1672 are cleared and f1488 goes up
 * by one. In a linked duel, while the other console's player has the turn, it sends link message 10
 * with 1 instead. Ov002_EndEventGroup counts back.
 * The condition is written the way round that keeps the original order of the two branches. */
#include "../game/ov002_duel.h"

struct ce288 {
    char _a[1484];
    int f1484;
    int f1488;
    int f1492;
    int f1496;
    char _b[172];
    int f1672;
};

extern struct ce288 gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_SendLinkMessage(int message, int header, unsigned short *payload, int bytes);

void Ov002_BeginEventGroup(void) {
    unsigned short local;
    if (gOv002_Chain.f1496 != 0) return;
    if (gOv002_Duel.linked == 0 ||
        gOv002_PlayerTypes[gOv002_Duel.turnPlayer] != 2) {
        int old = gOv002_Chain.f1484;
        gOv002_Chain.f1484 = old + 1;
        if (old != 0) return;
        gOv002_Chain.f1492 = 0;
        gOv002_Chain.f1672 = 0;
        gOv002_Chain.f1488++;
    } else {
        local = 1;
        Ov002_SendLinkMessage(10, -1, &local, 2);
    }
}
