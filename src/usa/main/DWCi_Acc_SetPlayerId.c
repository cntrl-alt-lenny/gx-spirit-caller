void DWCi_Acc_SetPlayerId(void *p, int value) {
    *(int *)((char *)p + 0x8) = value;
}
