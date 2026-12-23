/* func_0204545c: identical shape to func_0204543c — blx-thunk
 * through function pointer data_0219d9ec. 8 insns. sp3 signature.
 */

extern void (*data_0219d9ec)(int, int, int);

void func_0204545c(int a, int b, int c) {
    data_0219d9ec(a, b, c);
}
