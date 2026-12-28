/* Vram_DisableSubBgBanks: thunk — `disableBankForX_(gVramBankState_SubBg)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gVramBankState_SubBg[];

int Vram_DisableSubBgBanks(void) {
    return disableBankForX_(gVramBankState_SubBg);
}
