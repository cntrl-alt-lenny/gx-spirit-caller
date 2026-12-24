extern int Dwc_HasError(void);
extern void *DwcMatch_GetWork(void);
extern int func_020469b4(void);
extern int func_0204f820(void);

int func_02051d84(void (*fn)(int), int arg) {
    if (Dwc_HasError() != 0) goto fail;
    if (DwcMatch_GetWork() == 0) goto fail;
    if (*((unsigned char *)DwcMatch_GetWork() + 0x15) != 2) goto fail;

    if (func_020469b4() == 5) goto ok;
    if (func_020469b4() == 6) goto ok;

fail:
    return 0;

ok:
    if (*(int *)((char *)DwcMatch_GetWork() + 0x1a0) == 0xa) {
        void *p = DwcMatch_GetWork();
        *((unsigned char *)p + 0x16) = *((unsigned char *)DwcMatch_GetWork() + 0xd);
        func_0204f820();
        if (fn != 0) {
            fn(arg);
        }
    } else {
        *(void **)((char *)DwcMatch_GetWork() + 0x47c) = (void *)fn;
        *(int *)((char *)DwcMatch_GetWork() + 0x480) = arg;
        *((unsigned char *)DwcMatch_GetWork() + 0x1ae) = 1;
    }
    return 1;
}
