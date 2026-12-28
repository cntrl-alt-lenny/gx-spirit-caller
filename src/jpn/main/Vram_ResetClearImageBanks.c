/* Vram_ResetClearImageBanks: thunk — `resetBankForX_(gVramBankState_ClearImage)`. */

extern unsigned short resetBankForX_(unsigned short *p);
extern unsigned short gVramBankState_ClearImage[];

int Vram_ResetClearImageBanks(void) {
    return resetBankForX_(gVramBankState_ClearImage);
}
