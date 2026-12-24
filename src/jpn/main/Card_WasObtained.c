/* Card_WasObtained: thunk — `Card_HasMark(a, 0)`.
 *
 *     ldr ip, =Card_HasMark
 *     mov r1, #0
 *     bx  ip
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern int Card_HasMark(int a, int n);

int Card_WasObtained(int a) {
    return Card_HasMark(a, 0);
}
