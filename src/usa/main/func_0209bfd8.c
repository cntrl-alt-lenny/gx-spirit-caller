/* func_0209bfd8: returns the value stored at `data_021a837c`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_021a837c;

void *func_0209bfd8(void) {
    return data_021a837c;
}
