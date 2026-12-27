/* func_ov002_021e2b6c: per-tick countdown hub (33 band-callers).
 * Guarded by data_ov002_022ce1a8.f1496; if a card-list slot is in state 2,
 * fire Ov002_SendLinkMessage(10, -1, &arg, 2) with arg=0; otherwise decrement
 * the f1484 countdown. Sibling func_ov002_021e2a4c is the count-UP form.
 *
 * Struct externs are the anti-fold form (base + [#offset]); orig keeps the
 * symbol in a base register and uses an ldr offset, never folding sym+const
 * into one pool word.
 */
#include "../game/ov002_duel.h"

struct ce288 { char _a[1484]; int f1484; char _b[8]; int f1496; };

extern struct ce288 data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_SendLinkMessage(int message, int header, unsigned short *payload, int bytes);

void func_ov002_021e2b6c(void) {
    unsigned short local;
    if (data_ov002_022ce1a8.f1496 != 0) return;
    if (data_ov002_022cf08c.linked == 0 ||
        data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] != 2) {
        data_ov002_022ce1a8.f1484--;
    } else {
        local = 0;
        Ov002_SendLinkMessage(10, -1, &local, 2);
    }
}
