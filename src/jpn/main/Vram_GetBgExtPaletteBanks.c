/* Vram_GetBgExtPaletteBanks: read u16 at gVramBankState+0xe. */

extern char gVramBankState[];

unsigned int Vram_GetBgExtPaletteBanks(void) {
    return *(unsigned short *)(gVramBankState + 0xe);
}
