/* DwcData_GetReceiveState: indexed byte read at offset 0x1d of stride-0x30 record.
 *
 *     ldr r2, .L_0205234c
 *     mov r1, #0x30
 *     ldr r2, [r2, #0x0]
 *     mla r1, r0, r1, r2          ; r1 = data->p + idx*0x30
 *     ldrb r0, [r1, #0x1d]
 *     bx  lr
 *  .L_0205234c: .word gDwcDataWork
 *
 * Same `gDwcDataWork.p` chain as NNSi_G2dGetCellTransferState (slot pointer);
 * here we read the byte at +0x1d of the slot.
 */

extern char *gDwcDataWork;

unsigned char DwcData_GetReceiveState(int idx) {
    return *(unsigned char *)(gDwcDataWork + idx * 0x30 + 0x1d);
}
