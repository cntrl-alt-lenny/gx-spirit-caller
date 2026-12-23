/* DWCi_Acc_SetGsProfileId: u32 setter at offset 0x4.
 *
 *     str r1, [r0, #0x4]
 *     bx  lr
 */

void DWCi_Acc_SetGsProfileId(void *p, int value) {
    *(int *)((char *)p + 0x4) = value;
}
