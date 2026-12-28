/* Vram_DisableSubBgBanks: thunk — `disableBankForX_(gVramBankState_SubBg)`. */

extern unsigned int disableBankForX_(void *p);
extern char gVramBankState_SubBg[];

int Vram_DisableSubBgBanks(void) {
    return disableBankForX_(gVramBankState_SubBg);
}
