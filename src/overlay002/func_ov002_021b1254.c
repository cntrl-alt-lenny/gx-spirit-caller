#include "game/ov002_duel.h"

extern int func_ov002_0229c7f8(int arg);
extern void func_ov002_0229ade0(int a, int b, int c, int d);

int func_ov002_021b1254(void) {
    if (func_ov002_0229c7f8(3) != 0) {
        return 1;
    }
    if (data_ov002_022cf16c.selectionKind == 0) {
        goto is_zero;
    }
    if (data_ov002_022cf16c.selectionActive != 0) {
        goto is_one;
    }
    data_ov002_022cf16c.selectionActive = 1;
    func_ov002_0229ade0(3, 0, 0, 0);
is_one:
    return 1;
is_zero:
    data_ov002_022cf16c.selectionActive = 0;
    return 0;
}
