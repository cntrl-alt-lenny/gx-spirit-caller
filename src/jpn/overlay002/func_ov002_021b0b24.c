/* bl func_ov002_021b0a2c       ; helper1(...) — r0 = self at entry
 *   mov r1, r0; mov r0, r5; add r1, r4, r1
 *   bl func_ov002_021b0a74(self, arg1 + helper1_ret)
 */

extern int func_ov002_021b0a2c(int self);
extern void func_ov002_021b0a74(int self, int n);

void func_ov002_021b0b24(int self, int arg1) {
    int n = func_ov002_021b0a2c(self);
    func_ov002_021b0a74(self, arg1 + n);
}
