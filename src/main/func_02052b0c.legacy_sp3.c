/* func_02052b0c: stmfd-only + arg shuffle (a, b, c) → helper(1, a, b, c).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     mov ip, r1; mov r3, r2; mov r1, r0; mov r2, ip
 *     mov r0, #1; bl func_020529e8(1, a, b, c)
 *     pop
 */
extern int func_020529e8(int kind, int id, void *data, int size);

int func_02052b0c(int a, void *b, int c) {
    return func_020529e8(1, a, b, c);
}
