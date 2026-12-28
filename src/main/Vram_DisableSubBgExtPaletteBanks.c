/* Vram_DisableSubBgExtPaletteBanks: C-41 sibling — same shape as 0208cc18, mask 0x40000000,
 * data 021a631a.
 *
 * See `Vram_DisableSubObjExtPaletteBanks.c` for recipe rationale.
 */

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned int disableBankForX_(unsigned short *arg);
extern unsigned short gGxVramSubBgExtPlttBank[];

int Vram_DisableSubBgExtPaletteBanks(void) {
    DISPCNT &= ~0x40000000;
    return disableBankForX_(gGxVramSubBgExtPlttBank);
}
