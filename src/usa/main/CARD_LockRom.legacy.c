extern void CARDi_LockResource(int lockId, int resource);
extern int func_0209085c(int lockId);

void CARD_LockRom(unsigned short lockId) {
    CARDi_LockResource(lockId, 1);
    func_0209085c(lockId);
}
