/* Vram_DisableClearImageBanks: thunk — `disableBankForX_(gVramBankState_ClearImage)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gVramBankState_ClearImage[];

int Vram_DisableClearImageBanks(void) {
    return disableBankForX_(gVramBankState_ClearImage);
}
