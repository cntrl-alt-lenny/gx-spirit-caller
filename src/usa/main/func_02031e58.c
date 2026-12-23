/* func_02031e58: returns the value stored at `data_0219b1d0`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_0219b1d0;

void *func_02031e58(void) {
    return data_0219b1d0;
}
