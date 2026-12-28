/* Vram_ResetObjBanks: thunk — `resetBankForX_(gGxVramObjBank)`. */

extern unsigned short resetBankForX_(void *p);
extern char gGxVramObjBank[];

int Vram_ResetObjBanks(void) {
    return resetBankForX_(gGxVramObjBank);
}
