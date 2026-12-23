/* DWCi_Acc_GetFlags: extract bits [31:11] of `*p` (`(*p >> 11) & 0x1fffff`). */

unsigned int DWCi_Acc_GetFlags(unsigned int *p) {
    return (*p >> 11) & 0x1fffff;
}
