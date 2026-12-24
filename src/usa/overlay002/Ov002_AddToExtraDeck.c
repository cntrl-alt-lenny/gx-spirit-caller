/* Ov002_AddToExtraDeck: sibling of Ov002_PutOnBottomOfDeck for the 928-list /
 * cf0a4 count; passes arg1 through to Ov002_CopyCardWord. */
extern int data_ov002_022cf0a4[];
extern char data_ov002_022cf08c[];
extern void Ov002_CopyCardWord(int *slot, int arg1);
void Ov002_AddToExtraDeck(int arg0, int arg1) {
    int idx = (arg0 & 1) * 0x868;
    int count = *(int *)((char *)data_ov002_022cf0a4 + idx);
    Ov002_CopyCardWord((int *)(data_ov002_022cf08c + idx + 928) + count, arg1);
    *(int *)((char *)data_ov002_022cf0a4 + idx) =
        *(int *)((char *)data_ov002_022cf0a4 + idx) + 1;
}
