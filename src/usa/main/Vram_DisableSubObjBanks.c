/* Vram_DisableSubObjBanks: thunk — `disableBankForX_(gGxVramSubObjBank)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gGxVramSubObjBank[];

int Vram_DisableSubObjBanks(void) {
    return disableBankForX_(gGxVramSubObjBank);
}
