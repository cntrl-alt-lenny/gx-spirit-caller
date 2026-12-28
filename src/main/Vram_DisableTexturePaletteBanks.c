/* Vram_DisableTexturePaletteBanks: thunk — `disableBankForX_(gVramBankState_TexturePltt)`. */

extern unsigned int disableBankForX_(void *p);
extern char gVramBankState_TexturePltt[];

int Vram_DisableTexturePaletteBanks(void) {
    return disableBankForX_(gVramBankState_TexturePltt);
}
