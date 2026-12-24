/* Script_GetFrame: returns the value stored at `gScriptShared`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gScriptShared;

void *Script_GetFrame(void) {
    return gScriptShared;
}
