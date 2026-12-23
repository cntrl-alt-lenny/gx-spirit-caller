/* DWCi_Acc_SetFlags: thunk — `DWCi_Acc_SetMaskBits(a, b, 0xb, 0x1fffff)`. */

extern int DWCi_Acc_SetMaskBits(int a, int b, int c, int d);

int DWCi_Acc_SetFlags(int a, int b, int unused1, int unused2) {
    return DWCi_Acc_SetMaskBits(a, b, 0xb, 0x1fffff);
}
