/* func_0202baec: thunk — `func_0202bbe4(a, 2, b)` (a in r0, b was in r1).
 *
 *     ldr ip, =func_0202bbe4
 *     mov r2, r1            ; b → r2
 *     mov r1, #2            ; const → r1
 *     bx  ip
 *
 * 4 insns + 1 pool = 0x14 bytes.
 */

extern void func_0202bbe4(int a, int n, int b);

void func_0202baec(int a, int b) {
    func_0202bbe4(a, 2, b);
}
