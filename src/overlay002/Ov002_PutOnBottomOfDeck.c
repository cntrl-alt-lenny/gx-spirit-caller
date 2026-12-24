/* Ov002_PutOnBottomOfDeck: push onto player (arg0&1)'s 608-list — hand the next
 * free slot (cf16c+608 + count*4) plus arg1 to Ov002_CopyCardWord, then bump
 * the cf17c count (post-call re-read forced by aliasing). */
extern int data_ov002_022cf17c[];
extern char data_ov002_022cf16c[];
extern void Ov002_CopyCardWord(int *slot, int arg1);
void Ov002_PutOnBottomOfDeck(int arg0, int arg1) {
    int idx = (arg0 & 1) * 0x868;
    int count = *(int *)((char *)data_ov002_022cf17c + idx);
    Ov002_CopyCardWord((int *)(data_ov002_022cf16c + idx + 608) + count, arg1);
    *(int *)((char *)data_ov002_022cf17c + idx) =
        *(int *)((char *)data_ov002_022cf17c + idx) + 1;
}
