extern void func_02000b60(void *arg);
extern int  DWC_BM_Init(void *self);
extern int  DWC_Auth_CheckWiFiIDNeedCreate(int x);
extern void DWCi_AUTH_MakeWiFiID(void *self);

int func_02052bd4(void *self) {
    int flag = 0;
    int x;

    func_02000b60((void *)0x02000b8c);

    x = DWC_BM_Init(self);
    if (DWC_Auth_CheckWiFiIDNeedCreate(x) != 0) {
        DWCi_AUTH_MakeWiFiID(self);
        flag = 1;
    }

    if (x < 0) {
        return flag ? 2 : 3;
    }
    return flag ? 1 : 0;
}
