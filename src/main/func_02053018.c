/* func_02053018: minimal pass-through thunk to DWCi_Acc_IsDirty. */

extern void DWCi_Acc_IsDirty(void *p);

void func_02053018(void *p) {
    DWCi_Acc_IsDirty(p);
}
