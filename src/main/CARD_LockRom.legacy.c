extern void CARDi_LockResource(int lockId, int resource);
extern int func_02090944(int lockId);

void CARD_LockRom(unsigned short lockId) {
    CARDi_LockResource(lockId, 1);
    func_02090944(lockId);
}
