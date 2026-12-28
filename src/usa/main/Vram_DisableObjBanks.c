/* Vram_DisableObjBanks: thunk — `disableBankForX_(gGxVramObjBank)`. */

extern unsigned int disableBankForX_(void *p);
extern char gGxVramObjBank[];

int Vram_DisableObjBanks(void) {
    return disableBankForX_(gGxVramObjBank);
}
