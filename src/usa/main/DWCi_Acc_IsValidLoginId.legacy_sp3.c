/* DWCi_Acc_IsValidLoginId: returns 1 if DWCi_Acc_GetFlag_DataType() == 1 else 0.
 * sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    DWCi_Acc_GetFlag_DataType
 *     cmp   r0, #0x1
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern int DWCi_Acc_GetFlag_DataType(void);

int DWCi_Acc_IsValidLoginId(int unused0) {
    return DWCi_Acc_GetFlag_DataType() == 1 ? 1 : 0;
}
