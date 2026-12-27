extern void *gDwcControl;
extern int Dwc_HasError(void);
extern void func_02046788(void);
extern void Dwc_SetSessionState(int type);
extern void func_020513b8(int a0, int a1, void (*fn)(int a, int b, int c, int d, int e), int a2, int a3, int a4);
extern void func_020461ac(int a, int b, int c, int d, int e);

int func_02046eb8(int a0, int a1, int a2, int a3, int a4, int a5) {
    if (Dwc_HasError() != 0) {
        goto fail;
    }
    if (*(int *)((char *)gDwcControl + 0x24) == 3) {
        goto success;
    }
fail:
    return 0;
success:
    func_02046788();
    *(int *)((char *)gDwcControl + 0x80) = a2;
    {
        void *v = gDwcControl;
        *(int *)((char *)v + 0x84) = a3;
        Dwc_SetSessionState(5);
    }
    func_020513b8((a0 - 1) & 0xff, a1, func_020461ac, 0, a4, a5);
    return 1;
}
