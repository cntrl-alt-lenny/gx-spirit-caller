/* func_02054b88: returns the value stored at `data_0219e3f0`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_0219e3f0;

void *func_02054b88(int unused0) {
    return data_0219e3f0;
}
