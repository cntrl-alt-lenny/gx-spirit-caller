extern char *gDwcControl;
extern int Dwc_HasError(void);
extern void *func_0204681c(int key);
extern void func_020624e8(int);

int func_02046ad0(int key) {
    void *entry;
    if (gDwcControl == 0 || Dwc_HasError() != 0 ||
        (*(int *)(gDwcControl + 0x24) != 5 &&
         *(int *)(gDwcControl + 0x24) != 6)) return -1;
    entry = func_0204681c(key);
    if (entry == 0) return -2;
    func_020624e8((int)entry);
    return 0;
}
