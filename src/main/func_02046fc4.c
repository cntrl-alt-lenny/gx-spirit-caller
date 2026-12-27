extern char *gDwcControl;
extern int Dwc_HasError(void);
extern void Dwc_SetSessionState(int arg);
extern void func_020463dc(void *arg0, void *arg1);
extern void func_0204937c(int unused0, int unused1, int p2, int p3, int p4, int p5, int p6, int p7);

int func_02046fc4(int unused, int a1, int a2, int a3, int a4, int a5, int a6) {
    if (Dwc_HasError() != 0 || *(int *)(gDwcControl + 0x24) < 3 || *(int *)(gDwcControl + 0x24) == 4) {
        return 0;
    }
    *(int *)(gDwcControl + 0x78) = a1;
    *(int *)(gDwcControl + 0x7c) = a2;
    Dwc_SetSessionState(4);
    func_0204937c((int)(gDwcControl + 0xe0), (int)(gDwcControl + 0x1e0), (int)func_020463dc, 0, a3, a4, a5, a6);
    return 1;
}
