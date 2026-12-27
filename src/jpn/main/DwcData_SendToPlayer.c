/* push {r4, r5, r6, lr}
 *   mov r6, r1; mov r5, r2; mov r4, r3
 *   bl func_0204681c                      ; helper1(self)
 *   mov r1, r6; mov r2, r5; mov r3, r4
 *   bl func_020624f8                      ; helper2(helper1_ret, a, b, c)
 *   pop
 */

extern void *func_0204681c(int key);
extern void func_020624f8(void *self, char *a, int b, int c);

void DwcData_SendToPlayer(int self, void *a, int b, int c) {
    func_020624f8(func_0204681c(self), a, b, c);
}
