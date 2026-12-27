/* func_02057d2c: C-42 — helper1(c); helper2(a, b, c, helper1_result).
 *
 *   push {r4, r5, r6, lr}
 *   mov r4, r2; mov r6, r0; mov r5, r1
 *   mov r0, r4; bl func_020aaddc(c)
 *   mov r3, r0; mov r0, r6; mov r1, r5; mov r2, r4
 *   bl func_02057d5c(a, b, c, r)
 *   pop
 */

extern int func_020aaddc(int c);
extern int func_02057d5c(int ctx, int b, int data, int size);

int func_02057d2c(int a, int b, int c) {
    int r = func_020aaddc(c);
    return func_02057d5c(a, b, c, r);
}
