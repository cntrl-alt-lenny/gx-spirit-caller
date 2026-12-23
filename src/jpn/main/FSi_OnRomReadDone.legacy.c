/* FSi_OnRomReadDone: call FS_NotifyArchiveAsyncEnd(a0, flag) where flag = CARD_IsPulledOut(a0)?5:0.
 * STYLE-A epilogue (legacy mwcc 1.2/sp2p3). */
extern int CARD_IsPulledOut(int);
extern void FS_NotifyArchiveAsyncEnd(int, int);
void FSi_OnRomReadDone(int a0){
    FS_NotifyArchiveAsyncEnd(a0, CARD_IsPulledOut(a0) ? 5 : 0);
}
