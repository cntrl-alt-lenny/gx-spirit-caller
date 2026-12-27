void DWCi_Acc_SetGsProfileId(void *p, int value) {
    *(int *)((char *)p + 0x4) = value;
}
