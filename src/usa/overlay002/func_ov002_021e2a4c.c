/* func_ov002_021e2a4c: per-tick count-UP hub (33 band-callers); sibling of
 * the count-DOWN func_ov002_021e2b6c. Same guard + card-list-slot test; when
 * the slot is in state 2 it fires Ov002_SendLinkMessage(10, -1, &arg, 2) with
 * arg=1, otherwise it bumps the f1484 counter and (on the 0->1 edge only)
 * clears f1492/f1672 and bumps f1488.
 *
 * The || -inverted guard keeps the counter path inline and the dispatch path
 * out-of-line (else), matching the orig block order (mwcc emits the if-body
 * inline and the else branch out-of-line).
 */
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

extern struct ce288 data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_SendLinkMessage(int message, int header, unsigned short *payload, int bytes);

void func_ov002_021e2a4c(void) {
    unsigned short local;
    if (data_ov002_022ce1a8.f1496 != 0) return;
    if (data_ov002_022cf08c.linked == 0 ||
        data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] != 2) {
        int old = data_ov002_022ce1a8.f1484;
        data_ov002_022ce1a8.f1484 = old + 1;
        if (old != 0) return;
        data_ov002_022ce1a8.f1492 = 0;
        data_ov002_022ce1a8.f1672 = 0;
        data_ov002_022ce1a8.f1488++;
    } else {
        local = 1;
        Ov002_SendLinkMessage(10, -1, &local, 2);
    }
}
