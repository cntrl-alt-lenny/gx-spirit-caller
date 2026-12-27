int DWCi_Acc_GetPlayerId(void *p) {
    return *(int *)((char *)p + 0x8);
}
