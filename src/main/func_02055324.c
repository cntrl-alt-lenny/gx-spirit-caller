/* func_02055324: minimal pass-through thunk to OS_Sleep.
 *
 *     ldr  ip, .L_0205532c
 *     bx   ip
 * .L_0205532c: .word OS_Sleep
 *
 * 3 insns + 1 pool = 0x10 bytes.
 *
 * Tests whether mwcc-C emits the indirect `ldr ip; bx ip` form for a
 * zero-arg-adjustment tail call to a cross-TU function. PR #217
 * showed it does for 5-insn arg-rearranging thunks; this tests the
 * minimal case.
 */

extern void OS_Sleep(unsigned int delay);

void func_02055324(unsigned int p) {
    OS_Sleep(p);
}
