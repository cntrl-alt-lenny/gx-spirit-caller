/* Wireless_GetLinkWork: returns the value stored at `gWirelessLinkWork`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word gWirelessLinkWork
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gWirelessLinkWork;

void *Wireless_GetLinkWork(void) {
    return gWirelessLinkWork;
}
