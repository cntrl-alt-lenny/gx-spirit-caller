/* func_02031e2c: returns the value stored at `data_0219b1cc`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_0219b1cc;

void *func_02031e2c(void) {
    return data_0219b1cc;
}
