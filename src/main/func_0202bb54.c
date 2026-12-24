/* func_0202bb54: thunk — `Card_HasMark(a, 2)`.
 *
 *     ldr ip, =Card_HasMark
 *     mov r1, #2
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Card_HasMark(int a, int n);

int func_0202bb54(int a) {
    return Card_HasMark(a, 2);
}
