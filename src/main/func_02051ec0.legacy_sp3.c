extern char *DwcMatch_GetWork(void);
extern int Dwc_HasError(void);
extern int func_02051618(int a);

int func_02051ec0(void) {
    if (DwcMatch_GetWork() == 0) {
        goto ret0;
    }
    if (*(int *)(DwcMatch_GetWork() + 0x200) == 0) {
        goto ret0;
    }
    if (Dwc_HasError() == 0) {
        goto work;
    }
ret0:
    return 0;
work:
    {
        int r = func_02051618(*(int *)(DwcMatch_GetWork() + 0x200));
        return r == 0;
    }
}
