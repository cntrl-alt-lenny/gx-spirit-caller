/* Vram_ResetBgBanks: thunk — `resetBankForX_(gVramBankState_Bg)`. */

extern unsigned short resetBankForX_(unsigned short *p);
extern unsigned short gVramBankState_Bg[];

int Vram_ResetBgBanks(void) {
    return resetBankForX_(gVramBankState_Bg);
}
