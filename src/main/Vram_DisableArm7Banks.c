/* Vram_DisableArm7Banks: thunk — `disableBankForX_(gGxArm7VramBanks)`. */

extern unsigned int disableBankForX_(unsigned short *p);
extern unsigned short gGxArm7VramBanks[];

int Vram_DisableArm7Banks(void) {
    return disableBankForX_(gGxArm7VramBanks);
}
