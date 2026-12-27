extern int func_02090840(int lockId);
extern void CARDi_UnlockResource(int lockId, int resource);

void CARD_UnlockRom(unsigned short lockId) {
    func_02090840(lockId);
    CARDi_UnlockResource(lockId, 1);
}
