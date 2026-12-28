/* Vram_DisableBgBanks: thunk — `disableBankForX_(gVramBankState_Bg)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gVramBankState_Bg[];

int Vram_DisableBgBanks(void) {
    return disableBankForX_(gVramBankState_Bg);
}
