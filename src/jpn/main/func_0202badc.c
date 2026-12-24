/* func_0202badc: thunk — `Card_HasMark(a, 1)`.
 *
 *     ldr ip, =Card_HasMark
 *     mov r1, #1
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Card_HasMark(int a, int n);

int func_0202badc(int a) {
    return Card_HasMark(a, 1);
}
