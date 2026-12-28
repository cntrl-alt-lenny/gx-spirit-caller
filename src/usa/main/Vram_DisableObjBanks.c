/* Vram_DisableObjBanks: thunk — `disableBankForX_(gGxVramObjBank)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gGxVramObjBank[];

int Vram_DisableObjBanks(void) {
    return disableBankForX_(gGxVramObjBank);
}
