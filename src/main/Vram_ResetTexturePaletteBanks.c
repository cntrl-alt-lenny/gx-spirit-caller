/* Vram_ResetTexturePaletteBanks: thunk — `resetBankForX_(gVramBankState_TexturePltt)`. */

extern unsigned short resetBankForX_(unsigned short *p);
extern unsigned short gVramBankState_TexturePltt[];

int Vram_ResetTexturePaletteBanks(void) {
    return resetBankForX_(gVramBankState_TexturePltt);
}
