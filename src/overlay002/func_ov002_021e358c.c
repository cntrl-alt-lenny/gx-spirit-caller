/* func_ov002_021e358c: arg-shuffle trampoline -> func_021e2e80(0, arg0, arg1, 0).
 * arg0 routes r0->r3->r1 while r0 is reloaded to 0; r3 then re-zeroed. */
extern void func_ov002_021e2e80(int a, int b, int c, int d);

void func_ov002_021e358c(int arg0, int arg1) {
    func_ov002_021e2e80(0, arg0, arg1, 0);
}
