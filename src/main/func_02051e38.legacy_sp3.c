extern int Dwc_HasError(void);
extern char *DwcMatch_GetWork(void);
extern int func_020469b4(void);

int func_02051e38(void) {
    if (Dwc_HasError() != 0) {
        return 0;
    }
    if (DwcMatch_GetWork() == 0) {
        goto ret0;
    }
    if (func_020469b4() != 5) {
        goto ret0;
    }
    if (*(unsigned char *)(DwcMatch_GetWork() + 0x1a9) == 0) {
        goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}
