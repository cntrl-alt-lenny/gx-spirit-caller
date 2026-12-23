/* DWCi_Acc_GetPlayerId: u32 getter at offset 0x8.
 *
 *     ldr r0, [r0, #0x8]
 *     bx  lr
 */

int DWCi_Acc_GetPlayerId(void *p) {
    return *(int *)((char *)p + 0x8);
}
