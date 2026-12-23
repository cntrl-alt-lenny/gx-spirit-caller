/* DWCi_SetBuddyFriendData: if DWCi_Acc_GetFlag_DataType(a0) == 3, set bit 2 via
 * DWCi_Acc_SetFlags(a0, DWCi_Acc_GetFlags(a0) | 4). Bind the OR to a temp so mwcc emits
 * `orr r1,r0,#4` directly (the nested-call-as-arg form adds a redundant mov). */
extern int DWCi_Acc_GetFlag_DataType(int);
extern int DWCi_Acc_GetFlags(int);
extern void DWCi_Acc_SetFlags(int, int);
void DWCi_SetBuddyFriendData(int a0){
    if (DWCi_Acc_GetFlag_DataType(a0) == 3) {
        int v = DWCi_Acc_GetFlags(a0) | 4;
        DWCi_Acc_SetFlags(a0, v);
    }
}
