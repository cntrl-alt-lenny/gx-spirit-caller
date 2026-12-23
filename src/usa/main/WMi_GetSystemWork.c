/* WMi_GetSystemWork: returns the value stored at `data_021a8c4c`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_021a8c4c;

void *WMi_GetSystemWork(void) {
    return data_021a8c4c;
}
