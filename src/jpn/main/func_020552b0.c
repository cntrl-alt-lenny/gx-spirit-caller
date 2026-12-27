/* func_020552b0: minimal pass-through thunk to OS_Sleep.
 *
 * 3 insns + 1 pool = 0x10 bytes.
 *
 * Tests whether mwcc-C emits the indirect `ldr ip; bx ip` form for a zero-arg-adjustment tail call to
 * a cross-TU function.
 */

extern void OS_Sleep(unsigned int delay);

void func_020552b0(unsigned int p) {
    OS_Sleep(p);
}
