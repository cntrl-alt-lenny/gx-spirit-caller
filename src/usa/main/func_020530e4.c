/* func_020530e4: minimal pass-through thunk to DWCi_Acc_CreateUserData. */

extern void DWCi_Acc_CreateUserData(void *self, int value);

void func_020530e4(void *p, int arg1) {
    DWCi_Acc_CreateUserData(p, arg1);
}
