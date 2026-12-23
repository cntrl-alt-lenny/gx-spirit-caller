/* func_020325e0: returns the value stored at `data_0219b1d8`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_0219b1d8;

void *func_020325e0(void) {
    return data_0219b1d8;
}
