extern int Os_UnlockCardBus(int lockId);
extern void CARDi_UnlockResource(int lockId, int resource);

void CARD_UnlockRom(unsigned short lockId) {
    Os_UnlockCardBus(lockId);
    CARDi_UnlockResource(lockId, 1);
}
