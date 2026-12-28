/* Vram_ResetTextureBanks: thunk — `resetBankForX_(gVramBankState_Texture)`. */

extern unsigned short resetBankForX_(void *p);
extern char gVramBankState_Texture[];

int Vram_ResetTextureBanks(void) {
    return resetBankForX_(gVramBankState_Texture);
}
