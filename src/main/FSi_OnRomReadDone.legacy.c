extern int CARD_IsPulledOut(void);
extern void FS_NotifyArchiveAsyncEnd(int self, int);

void FSi_OnRomReadDone(int a0) {
    FS_NotifyArchiveAsyncEnd(a0, CARD_IsPulledOut() ? 5 : 0);
}
