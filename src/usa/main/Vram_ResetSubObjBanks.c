/* Vram_ResetSubObjBanks: thunk — `resetBankForX_(gGxVramSubObjBank)`. */

extern unsigned short resetBankForX_(unsigned short *p);
extern unsigned short gGxVramSubObjBank[];

int Vram_ResetSubObjBanks(void) {
    return resetBankForX_(gGxVramSubObjBank);
}
