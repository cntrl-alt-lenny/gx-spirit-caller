int DWCi_Acc_GetPlayerId(void *loginId) {
    return *(int *)((char *)loginId + 0x8);
}
