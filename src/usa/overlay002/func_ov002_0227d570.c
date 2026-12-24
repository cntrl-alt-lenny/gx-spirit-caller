/* push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl func_ov002_0227d508(self, arg)
 *   mov r2, r0; mov r0, r5; mov r1, r4
 *   bl func_ov002_0227d594(self, arg, n)
 *   pop
 */

extern int func_ov002_0227d508(void *self, int arg);
extern int func_ov002_0227d594(void *self, int arg, int n);

int func_ov002_0227d570(void *self, int arg) {
    int n = func_ov002_0227d508(self, arg);
    return func_ov002_0227d594(self, arg, n);
}
