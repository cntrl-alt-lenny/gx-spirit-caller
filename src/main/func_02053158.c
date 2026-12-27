/* func_02053158: minimal pass-through thunk to DWCi_Acc_CreateUserData. */

extern void DWCi_Acc_CreateUserData(void *self, int value);

void func_02053158(void *p, int arg1) {
    DWCi_Acc_CreateUserData(p, arg1);
}
