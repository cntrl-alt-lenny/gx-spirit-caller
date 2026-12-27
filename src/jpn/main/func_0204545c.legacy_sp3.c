/* func_0204545c: identical shape to Dwc_FreeMemory — blx-thunk
 * through function pointer data_0219d9ec. 8 insns. sp3 signature.
 */

extern int (*data_0219d9ec)(int, int, int);

int func_0204545c(int a, int b, int c) {
    return data_0219d9ec(a, b, c);
}
