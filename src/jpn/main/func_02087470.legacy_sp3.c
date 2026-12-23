/* func_02087470: sp3-routing tier (stmfd {lr}; sub sp,#4; ... ldmfd {pc}).
 * Guard on self->f8; if non-zero call func_02094e20(1 << self->f0, arg, 0).
 * Sibling of func_02087440 (.legacy_sp3.c) but with a 3rd const-0 arg.
 * NOTE: filename must be func_02087470.legacy_sp3.c to route through mwcc 1.2/sp4.
 */

struct Func02087558Self { int f0; int pad4; int f8; };

extern void func_02094e20(int x, int arg, int z);

void func_02087470(struct Func02087558Self *self, int arg) {
    if (self->f8 == 0) return;
    func_02094e20(1 << self->f0, arg, 0);
}
