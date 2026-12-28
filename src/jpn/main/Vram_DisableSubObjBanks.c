/* Vram_DisableSubObjBanks: thunk — `disableBankForX_(gGxVramSubObjBank)`. */

extern unsigned int disableBankForX_(void *p);
extern char gGxVramSubObjBank[];

int Vram_DisableSubObjBanks(void) {
    return disableBankForX_(gGxVramSubObjBank);
}
