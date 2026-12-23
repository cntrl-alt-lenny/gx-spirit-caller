/* DWCi_Acc_IsAuthentic: thunk — `DWCi_Acc_IsValidLoginId(p + 0x10)`. */

extern void DWCi_Acc_IsValidLoginId(void *p);

void DWCi_Acc_IsAuthentic(void *p) {
    DWCi_Acc_IsValidLoginId((char *)p + 0x10);
}
