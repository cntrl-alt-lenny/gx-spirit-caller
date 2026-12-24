/* func_0202bbdc: thunk — `Card_HasMark(a, 4)`.
 *
 *     ldr ip, =Card_HasMark
 *     mov r1, #4
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Card_HasMark(int a, int n);

int func_0202bbdc(int a) {
    return Card_HasMark(a, 4);
}
