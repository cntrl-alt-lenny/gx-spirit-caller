/* Vram_ResetTexturePaletteBanks: thunk — `resetBankForX_(gVramBankState_TexturePltt)`. */

extern unsigned short resetBankForX_(void *p);
extern char gVramBankState_TexturePltt[];

int Vram_ResetTexturePaletteBanks(void) {
    return resetBankForX_(gVramBankState_TexturePltt);
}
