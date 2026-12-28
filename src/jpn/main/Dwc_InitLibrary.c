extern void func_02000b60(void *unused);
struct DwcSettingsWork;
extern int DWC_BM_Init(struct DwcSettingsWork *work);
extern int  DWC_Auth_CheckWiFiIDNeedCreate(void);
extern int DWCi_AUTH_MakeWiFiID(void *self);

int Dwc_InitLibrary(void *self) {
    int flag = 0;
    int x;

    func_02000b60((void *)0x02000b8c);

    x = DWC_BM_Init(self);
    if (DWC_Auth_CheckWiFiIDNeedCreate() != 0) {
        DWCi_AUTH_MakeWiFiID(self);
        flag = 1;
    }

    if (x < 0) {
        return flag ? 2 : 3;
    }
    return flag ? 1 : 0;
}
