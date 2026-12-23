extern int  DWCi_Acc_GetFlags(void);
extern void DWCi_Acc_SetFlags(void *self, int flags);

void DWCi_Acc_SetFlag_DataType(void *self, int flags) {
    int v = DWCi_Acc_GetFlags();
    DWCi_Acc_SetFlags(self, (v & ~3) | flags);
}
