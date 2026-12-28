#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned int disableBankForX_(unsigned short *arg);
extern unsigned short gGxVramSubBgExtPlttBank[];

int Vram_DisableSubBgExtPaletteBanks(void) {
    DISPCNT &= ~0x40000000;
    return disableBankForX_(gGxVramSubBgExtPlttBank);
}
