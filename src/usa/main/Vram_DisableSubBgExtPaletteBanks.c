#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned int disableBankForX_(void *arg);
extern char gGxVramSubBgExtPlttBank[];

int Vram_DisableSubBgExtPaletteBanks(void) {
    DISPCNT &= ~0x40000000;
    return disableBankForX_(gGxVramSubBgExtPlttBank);
}
