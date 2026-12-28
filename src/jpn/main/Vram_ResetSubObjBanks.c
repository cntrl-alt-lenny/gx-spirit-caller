/* Vram_ResetSubObjBanks: thunk — `resetBankForX_(gGxVramSubObjBank)`. */

extern unsigned short resetBankForX_(void *p);
extern char gGxVramSubObjBank[];

int Vram_ResetSubObjBanks(void) {
    return resetBankForX_(gGxVramSubObjBank);
}
