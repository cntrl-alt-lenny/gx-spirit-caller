/* push {r4, lr}; mov r4, r0
 *   bl func_02097434; cmp r0, #0; moveq r0, #0; popeq
 *   mov r0, r4; bl func_02097574; mov r0, #1; pop
 */

extern int func_02097434(void *self);
extern void func_02097574(void *self);

int func_0207dc10(void *self) {
    if (func_02097434(self) == 0) return 0;
    func_02097574(self);
    return 1;
}
