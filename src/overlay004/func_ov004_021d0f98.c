typedef struct {
    char pad[0x54];
    int state;
    char pad2[0x3bb4];
    int count[2];
    int cards[2][10];
    int selection[2];
    int reset[4];
} Menu;
typedef struct {
    char pad[0xa60];
    int balance;
} Save;
extern Menu data_ov004_0220b500;
extern Save data_02104f4c;
typedef struct { int mode, unk4, unk8, y, start, unk14, flags; } State;
extern State data_ov004_022915e8;
extern int func_0202c028(int);
extern void func_0202ba94(int, int);
extern int func_0202bc24(int, int);
extern int func_0202c0c0(int);
extern int func_ov004_021d8798(State *s, int text, int flags);
extern int func_02008888(void);
extern void func_ov004_021d0168(int);
extern void func_ov004_021cfbec(int, int);
void func_ov004_021d0f98(int accept) {
    Menu *b = &data_ov004_0220b500;
    int side, i;
    if (accept) {
        int card = b->cards[1][b->selection[1]];
        int cost = func_0202c028(card) * 7 / 10;
        data_02104f4c.balance -= cost;
        func_0202ba94(card, 1);
        func_0202bc24(card, 1);
        func_ov004_021d8798(&data_ov004_022915e8, func_0202c0c0(0xe8), 1);
        func_02008888();
        func_ov004_021d0168(0);
        func_ov004_021d8798(&data_ov004_022915e8, func_0202c0c0(0x101), 1);
        --b->count[0];
        --b->count[1];
        for (side = 0; side < 2; side++) {
            int *row = (int *)b + (unsigned)side;
            for (i = row[0xf19]; i < *(int *)(unsigned long)(row + 0xf03); i++) {
                int *slot = ((int (*)[10])b)[side] + (unsigned)i;
                int *cards = slot + 0xf05;
                cards[0] = cards[1];
                func_ov004_021cfbec(i + side * 10, cards[0]);
            }
        }
        b->state = 14;
    } else {
        --b->state;
    }
    b->reset[0] = 0;
    b->reset[1] = 0;
    b->reset[2] = 0;
    b->reset[3] = 0;
    b->selection[0] = 0;
    b->selection[1] = 0;
}
