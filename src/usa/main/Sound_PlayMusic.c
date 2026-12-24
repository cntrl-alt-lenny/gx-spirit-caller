/* Sound_PlayMusic: forward call. Compute func_02037328(a, -1), then
 * tail into func_02037730(a, that, b, c, d, 1) with d and 1 on stack.
 *
 *   mvn r1,#0; bl func_02037328        -> func_02037328(a, -1)
 *   mov r1,r0 (result); r0=a; r2=b; r3=c
 *   str r4(d),[sp]; mov ip,#1; str ip,[sp,#4]
 *   bl func_02037730                    -> tail, value preserved
 */

extern int func_02037328(int a, int x);
extern int func_02037730(int a, int b, int c, int d, int e, int f);

int Sound_PlayMusic(int a, int b, int c, int d) {
    return func_02037730(a, func_02037328(a, -1), b, c, d, 1);
}
