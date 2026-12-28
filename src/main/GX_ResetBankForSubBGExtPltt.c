/* GX_ResetBankForSubBGExtPltt: C-41 sibling — mask 0x40000000, helper resetBankForX_,
 * data 021a631a.
 *
 * See `Vram_DisableSubObjExtPaletteBanks.c` for recipe rationale.
 */

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned short resetBankForX_(unsigned short *arg);
extern unsigned short gGxVramSubBgExtPlttBank[];

int GX_ResetBankForSubBGExtPltt(void) {
    DISPCNT &= ~0x40000000;
    return resetBankForX_(gGxVramSubBgExtPlttBank);
}
