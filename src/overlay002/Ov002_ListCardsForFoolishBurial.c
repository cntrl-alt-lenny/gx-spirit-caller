extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern int Card_IsMonster(int x);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned lo:1; unsigned pad:8; unsigned hi:8; unsigned pad2:2; };
void Ov002_ListCardsForFoolishBurial(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned idx = 0;
    if (*(unsigned *)((unsigned)data_ov002_022cf17c + side * 0x868) > idx) {
        struct Slot *row = (struct Slot *)((unsigned)data_ov002_022cf16c + side * 0x868 + 0x260);
        char *base = (char *)((unsigned)data_ov002_022cf16c + side * 0x868);
        do {
            if (Card_IsMonster(row->id) != 0) {
                if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, row->hi * 2 + row->lo) == 0) {
                    Ov002_AddToCardList(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x10));
    }
}




