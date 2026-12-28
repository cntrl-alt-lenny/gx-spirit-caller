/* Wifi_GetLinkTask: returns the value stored at `gWifiLinkTask`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word gWifiLinkTask
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gWifiLinkTask;

void *Wifi_GetLinkTask(void) {
    return gWifiLinkTask;
}
