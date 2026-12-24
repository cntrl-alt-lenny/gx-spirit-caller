/* Ov002_AddToExtraDeck: sibling of Ov002_PutOnBottomOfDeck for the 928-list /
 * cf184 count; passes arg1 through to Ov002_CopyCardWord. */
extern int data_ov002_022cf184[];
extern char data_ov002_022cf16c[];
extern void Ov002_CopyCardWord(int *slot, int arg1);
void Ov002_AddToExtraDeck(int arg0, int arg1) {
    int idx = (arg0 & 1) * 0x868;
    int count = *(int *)((char *)data_ov002_022cf184 + idx);
    Ov002_CopyCardWord((int *)(data_ov002_022cf16c + idx + 928) + count, arg1);
    *(int *)((char *)data_ov002_022cf184 + idx) =
        *(int *)((char *)data_ov002_022cf184 + idx) + 1;
}
