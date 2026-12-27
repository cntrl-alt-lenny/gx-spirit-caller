/* Dwc_FreeMemory: blx-thunk through function pointer
 * data_0219d9e8. 8 insns. sp3 signature (sub sp #4 + pop {pc}).
 */

/* The function pointer call uses r3 in the target (not r0).
 * Declaring the callee as taking 3 args reserves r0-r2 and
 * forces mwcc to pick r3 as the scratch for the indirect call. */
extern void (*data_0219d9e8)(int, void *, int);

void Dwc_FreeMemory(int a, void *b, int c) {
    data_0219d9e8(a, b, c);
}
