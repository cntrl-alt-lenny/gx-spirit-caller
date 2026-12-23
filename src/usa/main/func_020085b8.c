/* func_020085b8: returns the value stored at `data_02104e5c`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_02104e5c;

void *func_020085b8(void) {
    return data_02104e5c;
}
