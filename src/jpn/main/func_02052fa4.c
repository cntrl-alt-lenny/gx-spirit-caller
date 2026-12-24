/* func_02052fa4: minimal pass-through thunk to DWCi_Acc_IsDirty. */

extern int DWCi_Acc_IsDirty(void *p);

int func_02052fa4(void *p) {
    return DWCi_Acc_IsDirty(p);
}
