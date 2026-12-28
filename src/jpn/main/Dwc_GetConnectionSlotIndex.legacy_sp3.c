/* Dwc_GetConnectionSlotIndex: read byte 0 of *Gt2_GetConnectionData(). sp3 signature
 * (sub sp + 1-step pop into pc).
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    Gt2_GetConnectionData
 *     ldrb  r0, [r0, #0x0]
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

struct Gt2Connection;
extern void *Gt2_GetConnectionData(struct Gt2Connection *connection);

unsigned char Dwc_GetConnectionSlotIndex(void *arg0) {
    return ((unsigned char *)Gt2_GetConnectionData(arg0))[0];
}
