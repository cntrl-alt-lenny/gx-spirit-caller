/* func_0204590c: returns the value stored at `data_0219d8f0`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_0219d8f0;

void *func_0204590c(void) {
    return data_0219d8f0;
}
