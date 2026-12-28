/* Dwc_GetConnectionPlayerId: twin of Dwc_GetConnectionSlotIndex — byte 1 of
 * *Gt2_GetConnectionData(). sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    Gt2_GetConnectionData
 *     ldrb  r0, [r0, #0x1]
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

struct Gt2Connection;
extern void *Gt2_GetConnectionData(struct Gt2Connection *connection);

unsigned char Dwc_GetConnectionPlayerId(void *arg0) {
    return ((unsigned char *)Gt2_GetConnectionData(arg0))[1];
}
