/* CARD_IsPulledOut: returns the value stored at `data_021a8c40`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_021a8c40;

void *CARD_IsPulledOut(void) {
    return data_021a8c40;
}
