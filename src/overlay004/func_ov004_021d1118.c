typedef struct {
    char pad0[0x54];
    int step;
    char pad58[0x3bb4];
    int count[2];
    int cards[2][10];
    int selected[2];
    int ready[2];
    int timer[2];
    int unknown;
    int cursor;
    int mode;
} State;
extern State data_ov004_0220b500;
extern void func_0202bae4(int self, int arg);
extern void func_0202ba94(int arg0, int arg1);
extern int func_02008888(void);
extern void func_ov004_021d0530(int id);
extern void func_ov004_021cfbec(int id, int flag);
extern void func_ov004_021d0e98(int enable);
extern void func_ov004_021d05f4(int enable);
void func_ov004_021d1118(int trade) {
    State *b = &data_ov004_0220b500;
    int i, j;
    int *cards;
    int base;
    if (trade != 0) {
        int theirs = b->cards[1][b->selected[1]];
        func_0202bae4(b->cards[0][b->selected[0]], 1);
        func_0202ba94(theirs, 1);
        func_ov004_021d0530(0xe8);
        func_02008888();
        func_ov004_021d0530(0);
        b->count[0]--;
        b->count[1]--;
        for (i = 0, cards = (int *)b, base = 0; i < 2; i++, cards += 10, base += 10) {
            /* b->count[i] (offset 0x3c0c); the member form does not match. */
            for (j = b->selected[i]; j < ((int *)b + i)[0xf03]; j++) {
                /* &b->cards[i][j] (offset 0x3c14); the member form does not match. */
                int *card = (int *)((char *)cards + ((unsigned int)j << 2) + 0x3c14);
                card[0] = card[1];
                func_ov004_021cfbec(j + base, card[0]);
            }
        }
    }
    func_ov004_021d0e98(0);
    b->ready[0] = 0;
    b->ready[1] = 0;
    b->timer[0] = 0;
    b->timer[1] = 0;
    b->selected[0] = 0;
    b->selected[1] = 0;
    b->step--;
    func_ov004_021d05f4(1);
    func_ov004_021d0530((b->mode ? 9 : 12) + 0x3b6);
}
