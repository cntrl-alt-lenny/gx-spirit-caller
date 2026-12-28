extern unsigned int disableBankForX_(void *data);
extern char gVramBankState_BgExtPltt[];
int Vram_DisableBgExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return disableBankForX_(gVramBankState_BgExtPltt);
}
