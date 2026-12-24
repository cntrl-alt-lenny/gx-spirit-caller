extern char *gDwcControl;
extern int Dwc_HasError(void);
extern void *func_02046888(int key);
extern void func_0206255c(int);

int func_02046b3c(int key) {
    void *entry;
    if (gDwcControl == 0 || Dwc_HasError() != 0 ||
        (*(int *)(gDwcControl + 0x24) != 5 &&
         *(int *)(gDwcControl + 0x24) != 6)) return -1;
    entry = func_02046888(key);
    if (entry == 0) return -2;
    func_0206255c((int)entry);
    return 0;
}
