/* Vram_ResetSubBgBanks: thunk — `resetBankForX_(gVramBankState_SubBg)`. */

extern unsigned short resetBankForX_(void *p);
extern char gVramBankState_SubBg[];

int Vram_ResetSubBgBanks(void) {
    return resetBankForX_(gVramBankState_SubBg);
}
