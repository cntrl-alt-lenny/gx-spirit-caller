extern void CARDi_LockResource(int lockId, int resource);
extern int Os_LockCardBus(int lockId);

void CARD_LockRom(unsigned short lockId) {
    CARDi_LockResource(lockId, 1);
    Os_LockCardBus(lockId);
}
