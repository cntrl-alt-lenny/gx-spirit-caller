/* Vram_DisableTextureBanks: thunk — `disableBankForX_(gVramBankState_Texture)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gVramBankState_Texture[];

int Vram_DisableTextureBanks(void) {
    return disableBankForX_(gVramBankState_Texture);
}
