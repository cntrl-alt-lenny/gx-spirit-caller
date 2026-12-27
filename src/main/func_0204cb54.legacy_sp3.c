extern void *DwcMatch_GetWork(void);
extern void func_0204bd8c(void);
extern void DwcMatch_Fail(int kind, int detail);
extern void GsNat_CancelNegotiation(int a);
extern void func_0204bf00(void);
extern void DwcMatch_SetState(int state);
extern int func_0204ce90(void *a);

int func_0204cb54(int unused0) {
    int ret = 1;
    void *p;

    if (*(unsigned char *)((char *)DwcMatch_GetWork() + 0x15) != 3) {
        goto mainwork;
    }

    if (*(unsigned char *)((char *)DwcMatch_GetWork() + 0xd) != 0) {
        func_0204bd8c();
    }
    DwcMatch_Fail(6, 0xfffec5d2);
    return 0;

mainwork:
    p = DwcMatch_GetWork();
    *(unsigned char *)((char *)p + 0x14) = *(unsigned char *)((char *)DwcMatch_GetWork() + 0xd);
    *(int *)((char *)DwcMatch_GetWork() + 0x208) = 0;
    if (*(int *)((char *)DwcMatch_GetWork() + 0x19c) != 0) {
        GsNat_CancelNegotiation(*(int *)((char *)DwcMatch_GetWork() + 0x19c));
        *(int *)((char *)DwcMatch_GetWork() + 0x19c) = 0;
    }
    if (*(unsigned char *)((char *)DwcMatch_GetWork() + 0xd) != 0) {
        func_0204bf00();
    } else {
        DwcMatch_SetState(4);
        ret = func_0204ce90(0);
    }
    return ret;
}
