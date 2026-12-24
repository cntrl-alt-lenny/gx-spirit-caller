#include "../game/ov002_duel.h"

extern int Ov002_IsScreenCommandBusy(int arg);
extern int func_ov002_0229acd0(int a, int b, int c, int d);

int func_ov002_021b1174(void) {
    if (Ov002_IsScreenCommandBusy(3) != 0) {
        return 1;
    }
    if (data_ov002_022cf08c.selectionKind == 0) {
        goto is_zero;
    }
    if (data_ov002_022cf08c.selectionActive != 0) {
        goto is_one;
    }
    data_ov002_022cf08c.selectionActive = 1;
    func_ov002_0229acd0(3, 0, 0, 0);
is_one:
    return 1;
is_zero:
    data_ov002_022cf08c.selectionActive = 0;
    return 0;
}
