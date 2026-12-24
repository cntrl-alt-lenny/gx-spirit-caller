/* func_ov002_0229cd1c: thunk — `Link_Send(5, a, b, d)`. Same shape
 * as the anchor GsMem_Free (`func_0204548c(5, a, 0, d)`) but
 * passes the original arg1 as `b` rather than zero, and targets a
 * different function.
 *
 *     ldr ip, .L_0229cd30
 *     mov r2, r1
 *     mov r1, r0
 *     mov r0, #0x5
 *     bx  ip
 * .L_0229cd30: .word Link_Send
 */

extern int Link_Send(int a, int b, int c);

int func_ov002_0229cd1c(int a, int b) {
    return Link_Send(5, a, b);
}
