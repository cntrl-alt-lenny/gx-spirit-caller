/* Vram_ResetObjBanks: thunk — `resetBankForX_(gGxVramObjBank)`. */

extern unsigned short resetBankForX_(unsigned short *p);
extern unsigned short gGxVramObjBank[];

int Vram_ResetObjBanks(void) {
    return resetBankForX_(gGxVramObjBank);
}
