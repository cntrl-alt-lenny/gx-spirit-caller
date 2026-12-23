/* func_ov004_021d2440: init the 2211230/22112d8 records (021cfac0 + the
 * 021c9eb4 handle-reset) and reset slot 0; returns 1. */
#include "../game/ov004_core.h"

extern void func_02021b58(void);
extern void func_ov004_021cfac0(void *p);
extern void func_ov004_021c9eb4(void *rec);
extern void func_ov004_021d0514(int x);

int func_ov004_021d2440(void) {
    func_02021b58();
    func_ov004_021cfac0(&data_ov004_0220b2a0.model);
    func_ov004_021c9eb4(&data_ov004_0220b2a0.sprites);
    func_ov004_021d0514(0);
    return 1;
}
