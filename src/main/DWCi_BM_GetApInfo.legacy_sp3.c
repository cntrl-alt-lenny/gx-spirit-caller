/* DWCi_BM_GetApInfo: sibling of DWCi_BACKUPlRead (LIT=0x300). */
extern int data_0219da78;
extern int func_02043ca4(int p, int lit, int arg);

int DWCi_BM_GetApInfo(int arg) {
    return func_02043ca4(data_0219da78, 0x300, arg) != 0;
}
