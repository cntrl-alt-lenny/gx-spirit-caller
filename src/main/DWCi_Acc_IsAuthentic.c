/* DWCi_Acc_IsAuthentic: is the login ID at 0x10 a valid one? */

extern int DWCi_Acc_IsValidLoginId(const void *login);

int DWCi_Acc_IsAuthentic(const void *p) {
    return DWCi_Acc_IsValidLoginId((const char *)p + 0x10);
}
