/* Dwc_AllocMemory: identical shape to Dwc_FreeMemory — blx-thunk
 * through function pointer gDwcAllocFunc. 8 insns. sp3 signature.
 */

extern int (*gDwcAllocFunc)(int, int, int);

int Dwc_AllocMemory(int a, int b, int c) {
    return gDwcAllocFunc(a, b, c);
}
