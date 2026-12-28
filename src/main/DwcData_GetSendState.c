/* DwcData_GetSendState: indexed byte read at offset 0x1c of stride-0x30 record.
 * Sibling of DwcData_GetReceiveState; offset differs by 1.
 *
 *     ldr r2, .L_02052368
 *     mov r1, #0x30
 *     ldr r2, [r2, #0x0]
 *     mla r1, r0, r1, r2
 *     ldrb r0, [r1, #0x1c]
 *     bx  lr
 */

extern char *gDwcDataWork;

unsigned char DwcData_GetSendState(int idx) {
    return *(unsigned char *)(gDwcDataWork + idx * 0x30 + 0x1c);
}
