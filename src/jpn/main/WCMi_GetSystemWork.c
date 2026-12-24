/* WCMi_GetSystemWork: returns the value stored at `gWcmWork`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gWcmWork;

void *WCMi_GetSystemWork(void) {
    return gWcmWork;
}
