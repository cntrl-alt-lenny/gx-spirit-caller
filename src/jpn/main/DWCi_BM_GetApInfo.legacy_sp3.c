/* DWCi_BM_GetApInfo: sibling of DWCi_BACKUPlRead (LIT=0x300). */
extern int data_0219d998;
extern int func_02043c54(int p, int lit, int arg);

int DWCi_BM_GetApInfo(int arg) {
    return func_02043c54(data_0219d998, 0x300, arg) != 0;
}
