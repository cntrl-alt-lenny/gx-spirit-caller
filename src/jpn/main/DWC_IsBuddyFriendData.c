extern int DWCi_Acc_GetFlag_DataType(int a0);
extern int DWCi_Acc_GetFlags(int a0);

int DWC_IsBuddyFriendData(int a0) {
    int result;
    if (DWCi_Acc_GetFlag_DataType(a0) == 3) {
        result = (DWCi_Acc_GetFlags(a0) & 4) == 4;
    } else {
        result = 0;
    }
    return result;
}
