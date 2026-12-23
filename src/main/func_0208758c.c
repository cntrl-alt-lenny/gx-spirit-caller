/* func_0208758c: default tier (stmdb {r4,lr}; ldmia {r4,pc}). Cache arg0
 * in r4; guard on self->f8; if non-zero call
 * func_02095030(1 << self->f0, 0, 0, 0) then clear self->f8.
 * The single 0 is materialized once (r1) and mirrored into r2/r3.
 */

struct Func0208758cSelf { int f0; int pad4; int f8; };

extern void func_02095030(int a, int b, int c, int d);

void func_0208758c(struct Func0208758cSelf *self) {
    if (self->f8 == 0) return;
    func_02095030(1 << self->f0, 0, 0, 0);
    self->f8 = 0;
}
