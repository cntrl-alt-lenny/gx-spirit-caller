/* NNS_SndArcGetCurrent: returns the value stored at `gSndArcCurrent`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gSndArcCurrent;

void *NNS_SndArcGetCurrent(void) {
    return gSndArcCurrent;
}
