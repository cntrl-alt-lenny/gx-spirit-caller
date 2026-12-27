/* func_02052ff4: minimal pass-through thunk to DWCi_Acc_ClearDirty. */

extern void DWCi_Acc_ClearDirty(void *obj);

void func_02052ff4(void *p) {
    DWCi_Acc_ClearDirty(p);
}
