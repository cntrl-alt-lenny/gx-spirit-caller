extern unsigned int disableBankForX_(void *data);
extern char gVramBankState_ObjExtPltt[];
int Vram_DisableObjExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return disableBankForX_(gVramBankState_ObjExtPltt);
}
