int DWCi_Acc_GetGsProfileId(void *p) {
    return *(int *)((char *)p + 0x4);
}
