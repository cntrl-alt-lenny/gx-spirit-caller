/* Vram_ResetObjExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
extern unsigned short resetBankForX_(unsigned short *data);
extern unsigned short gVramBankState_ObjExtPltt[];
int Vram_ResetObjExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return resetBankForX_(gVramBankState_ObjExtPltt);
}
