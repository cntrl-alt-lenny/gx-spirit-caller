/* Vram_ResetSubBgBanks: thunk — `resetBankForX_(gVramBankState_SubBg)`. */

extern unsigned short resetBankForX_(unsigned short *p);
extern unsigned short gVramBankState_SubBg[];

int Vram_ResetSubBgBanks(void) {
    return resetBankForX_(gVramBankState_SubBg);
}
