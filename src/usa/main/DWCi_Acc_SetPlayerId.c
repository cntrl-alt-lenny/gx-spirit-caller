/* DWCi_Acc_SetPlayerId: u32 setter at offset 0x8. Sibling of DWCi_Acc_SetGsProfileId.
 *
 *     str r1, [r0, #0x8]
 *     bx  lr
 */

void DWCi_Acc_SetPlayerId(void *p, int value) {
    *(int *)((char *)p + 0x8) = value;
}
