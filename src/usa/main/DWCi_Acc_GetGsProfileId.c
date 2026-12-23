/* DWCi_Acc_GetGsProfileId: u32 getter at offset 0x4.
 *
 *     ldr r0, [r0, #0x4]
 *     bx  lr
 */

int DWCi_Acc_GetGsProfileId(void *p) {
    return *(int *)((char *)p + 0x4);
}
