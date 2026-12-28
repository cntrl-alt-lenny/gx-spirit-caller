/* Mb_HasTaskWorker: returns 1 iff `*gMbTaskWorker` is non-zero.
 * Same shape as Dwc_HasError on a different data global.
 *
 *     ldr r0, .L_020a5890
 *     ldr r0, [r0, #0x0]
 *     cmp r0, #0x0
 *     movne r0, #0x1
 *     moveq r0, #0x0
 *     bx  lr
 */

extern int gMbTaskWorker;

int Mb_HasTaskWorker(void) {
    return gMbTaskWorker != 0;
}
