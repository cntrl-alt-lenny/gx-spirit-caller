/* Wireless_GetLinkWork: returns the value stored at `gWirelessLinkWork`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gWirelessLinkWork;

void *Wireless_GetLinkWork(void) {
    return gWirelessLinkWork;
}
