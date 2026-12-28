/* Counts back what Ov002_BeginEventGroup counted (33 callers). In a linked duel, while the other
 * console's player has the turn, it sends link message 10 with 0 instead.
 * The member access keeps the base register plus offset of the original. */
#include "../game/ov002_duel.h"

struct ce288 { char _a[1484]; int f1484; char _b[8]; int f1496; };

extern struct ce288 gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_SendLinkMessage(int message, int header, unsigned short *payload, int bytes);

void Ov002_EndEventGroup(void) {
    unsigned short local;
    if (gOv002_Chain.f1496 != 0) return;
    if (gOv002_Duel.linked == 0 ||
        gOv002_PlayerTypes[gOv002_Duel.turnPlayer] != 2) {
        gOv002_Chain.f1484--;
    } else {
        local = 0;
        Ov002_SendLinkMessage(10, -1, &local, 2);
    }
}
