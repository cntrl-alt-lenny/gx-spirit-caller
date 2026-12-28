/* Vram_ResetClearImageBanks: thunk — `resetBankForX_(gVramBankState_ClearImage)`. */

extern unsigned short resetBankForX_(void *p);
extern char gVramBankState_ClearImage[];

int Vram_ResetClearImageBanks(void) {
    return resetBankForX_(gVramBankState_ClearImage);
}
