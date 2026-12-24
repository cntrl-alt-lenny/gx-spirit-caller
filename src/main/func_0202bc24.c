/* func_0202bc24: thunk — `Card_SetMark(a, 7, b)` (a in r0, b was in r1).
 *
 *     ldr ip, =Card_SetMark
 *     mov r2, r1            ; b → r2
 *     mov r1, #7            ; const → r1
 *     bx  ip
 *
 * 4 insns + 1 pool = 0x14 bytes.
 */

extern void Card_SetMark(int a, int n, int b);

void func_0202bc24(int a, int b) {
    Card_SetMark(a, 7, b);
}
