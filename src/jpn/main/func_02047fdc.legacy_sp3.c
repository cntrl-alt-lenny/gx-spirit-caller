extern char *gDwcLogin;
extern void DwcAuth_FreeResources(void);
extern void func_02040384(void);
extern void Dwc_FreeMemory(int a, void *b, int c);

void func_02047fdc(void) {
    if (*(void **)(gDwcLogin + 0x24) != 0) {
        func_02040384();
        DwcAuth_FreeResources();
        Dwc_FreeMemory(0, *(void **)(gDwcLogin + 0x24), 0);
        *(void **)(gDwcLogin + 0x24) = 0;
    }
    gDwcLogin = 0;
}
