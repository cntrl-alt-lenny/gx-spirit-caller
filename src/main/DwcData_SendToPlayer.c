/* DwcData_SendToPlayer: C-42 — 2-helper with arg pass-through.
 *
 *   push {r4, r5, r6, lr}
 *   mov r6, r1; mov r5, r2; mov r4, r3
 *   bl func_02046888                      ; helper1(self)
 *   mov r1, r6; mov r2, r5; mov r3, r4
 *   bl func_0206256c                      ; helper2(helper1_ret, a, b, c)
 *   pop
 */

extern void *func_02046888(int key);
extern void func_0206256c(void *self, char *a, int b, int c);

void DwcData_SendToPlayer(int self, void *a, int b, int c) {
    func_0206256c(func_02046888(self), a, b, c);
}
