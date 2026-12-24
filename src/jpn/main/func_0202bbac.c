/* func_0202bbac: thunk — `Card_HasMark(a, 5)`.
 *
 *     ldr ip, =Card_HasMark
 *     mov r1, #5
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Card_HasMark(int a, int n);

int func_0202bbac(int a) {
    return Card_HasMark(a, 5);
}
