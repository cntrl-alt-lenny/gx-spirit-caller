/* SOCL_LinkIsOn: call func + return bool. Style A epilogue → .legacy.c
 * (mwcc 1.2/sp2p3).
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    WCM_GetApMacAddress
 *     cmp   r0, #0x0
 *     movne r0, #0x1
 *     moveq r0, #0x0
 *     add   sp, sp, #0x4
 *     ldmia sp!, {lr}
 *     bx    lr
 */

extern int WCM_GetApMacAddress(void);

int SOCL_LinkIsOn(void) {
    return WCM_GetApMacAddress() != 0;
}
