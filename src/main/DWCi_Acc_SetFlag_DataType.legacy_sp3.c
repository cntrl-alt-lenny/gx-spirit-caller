extern unsigned int DWCi_Acc_GetFlags(const void *record);
extern int DWCi_Acc_SetFlags(void *record, int flags);

void DWCi_Acc_SetFlag_DataType(void *self, int flags) {
    int v = DWCi_Acc_GetFlags(self);
    DWCi_Acc_SetFlags(self, (v & ~3) | flags);
}
