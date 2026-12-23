/* DWCi_Acc_GetFlag_DataType: return DWCi_Acc_GetFlags() & 3. sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    DWCi_Acc_GetFlags
 *     and   r0, r0, #0x3
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern int DWCi_Acc_GetFlags(void);

int DWCi_Acc_GetFlag_DataType(void) {
    return DWCi_Acc_GetFlags() & 3;
}
