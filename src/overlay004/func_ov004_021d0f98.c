typedef struct {
    char pad[0x54];
    int state;
    char pad58[0x3bb4];
    int count[2];
    int cards[2][10];
    int selection[2];
    int flags[2];
    int transition[2];
} State;
typedef struct {
    char pad[0xa60];
    int balance;
} Save;
extern State data_ov004_0220b500;
extern Save data_02104f4c;
extern char data_ov004_022915e8[];
extern int func_0202c028(int);
extern void func_0202ba94(int, int);
extern void func_0202bc24(int, int);
extern char *func_0202c0c0(int id);
extern int func_ov004_021d8798(void *, char *, int);
extern int func_02008888(void);
extern void func_ov004_021d0168(int);
extern void func_ov004_021cfbec(int, int);
void func_ov004_021d0f98(int accept) {
    State *b = &data_ov004_0220b500;
    int side, i;
    if (accept) {
        int card = b->cards[1][b->selection[1]];
        data_02104f4c.balance -= func_0202c028(card) * 7 / 10;
        func_0202ba94(card, 1);
        func_0202bc24(card, 1);
        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0xe8), 1);
        func_02008888();
        func_ov004_021d0168(0);
        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0x101), 1);
        b->count[0]--;
        b->count[1]--;
        for (side = 0; side < 2; side++) {
            /* b->count[side] (offset 0x3c0c); the member form does not match. */
            for (i = b->selection[side]; i < ((int *)b + side)[0xf03]; i++) {
                /* &b->cards[side][i] (offset 0x3c14); the member form does not match. */
                int *slot = (int *)((int (*)[10])b + side) + (unsigned int)i + 0xf05;
                slot[0] = slot[1];
                func_ov004_021cfbec(i + side * 10, slot[0]);
            }
        }
        b->state = 14;
    } else {
        b->state--;
    }
    b->flags[0] = 0;
    b->flags[1] = 0;
    b->transition[0] = 0;
    b->transition[1] = 0;
    b->selection[0] = 0;
    b->selection[1] = 0;
}
