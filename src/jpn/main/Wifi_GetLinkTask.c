/* Wifi_GetLinkTask: returns the value stored at `data_0219b1f8`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_0219b1f8;

void *Wifi_GetLinkTask(void) {
    return data_0219b1f8;
}
