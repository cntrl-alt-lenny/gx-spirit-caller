/* Vram_DisableTexturePaletteBanks: thunk — `disableBankForX_(gVramBankState_TexturePltt)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gVramBankState_TexturePltt[];

int Vram_DisableTexturePaletteBanks(void) {
    return disableBankForX_(gVramBankState_TexturePltt);
}
