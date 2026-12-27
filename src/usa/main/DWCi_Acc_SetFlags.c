extern int DWCi_Acc_SetMaskBits(int *word, int value, int shift, int mask);

int DWCi_Acc_SetFlags(void *record, int flags) {
    return DWCi_Acc_SetMaskBits(record, flags, 0xb, 0x1fffff);
}
