/* GX_DisableBankForLCDC: thunk — `disableBankForX_(gVramBankState)`. */

extern unsigned int disableBankForX_(void *p);
extern char gVramBankState[];

int GX_DisableBankForLCDC(void) {
    return disableBankForX_(gVramBankState);
}
