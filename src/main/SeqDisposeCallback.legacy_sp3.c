/* SeqDisposeCallback: DisposeCallback(a0, a2, a3); SND_InvalidateSeqData(a0, a0+a1). legacy_sp3 tier
 * (1.2/sp4). */
extern void DisposeCallback(int, int, int);
extern void SND_InvalidateSeqData(int, int);
void SeqDisposeCallback(int a0, int a1, int a2, int a3){
    DisposeCallback(a0, a2, a3);
    SND_InvalidateSeqData(a0, a0 + a1);
}
