/* Vram_DisableClearImageBanks: thunk — `disableBankForX_(gVramBankState_ClearImage)`. */

extern unsigned int disableBankForX_(void *p);
extern char gVramBankState_ClearImage[];

int Vram_DisableClearImageBanks(void) {
    return disableBankForX_(gVramBankState_ClearImage);
}
