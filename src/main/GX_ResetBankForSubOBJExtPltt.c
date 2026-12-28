/* GX_ResetBankForSubOBJExtPltt: C-41 sibling — mask 0x80000000, helper resetBankForX_,
 * data 021a631c.
 *
 * See `Vram_DisableSubObjExtPaletteBanks.c` for recipe rationale.
 */

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned short resetBankForX_(unsigned short *arg);
extern unsigned short gVramBankState_SubObjExtPltt[];

int GX_ResetBankForSubOBJExtPltt(void) {
    DISPCNT &= ~0x80000000;
    return resetBankForX_(gVramBankState_SubObjExtPltt);
}
