/* func_020221d0: returns the value stored at `data_02197354`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_02197354;

void *func_020221d0(void) {
    return data_02197354;
}
