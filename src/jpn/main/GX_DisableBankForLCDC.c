/* GX_DisableBankForLCDC: thunk — `disableBankForX_(gVramBankState)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gVramBankState[];

int GX_DisableBankForLCDC(void) {
    return disableBankForX_(gVramBankState);
}
