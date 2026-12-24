/* Card_IsNew: thunk — `Card_HasMark(a, 3)`.
 *
 *     ldr ip, =Card_HasMark
 *     mov r1, #3
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Card_HasMark(int a, int n);

int Card_IsNew(int a) {
    return Card_HasMark(a, 3);
}
