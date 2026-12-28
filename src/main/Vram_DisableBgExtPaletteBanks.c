/* Vram_DisableBgExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
extern unsigned int disableBankForX_(unsigned short *data);
extern unsigned short gVramBankState_BgExtPltt[];
int Vram_DisableBgExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return disableBankForX_(gVramBankState_BgExtPltt);
}
