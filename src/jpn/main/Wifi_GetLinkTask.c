/* Wifi_GetLinkTask: returns the value stored at `gWifiLinkTask`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gWifiLinkTask;

void *Wifi_GetLinkTask(void) {
    return gWifiLinkTask;
}
