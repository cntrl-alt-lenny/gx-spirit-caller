/* Sleep_IsDisabled: returns the value stored at `gSaveState`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gSaveState;

void *Sleep_IsDisabled(void) {
    return gSaveState;
}
