/* func_0202c95c: returns the value stored at `gCardText`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gCardText;

void *func_0202c95c(void) {
    return gCardText;
}
