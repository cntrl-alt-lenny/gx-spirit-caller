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
extern State data_ov004_0220b2a0;
extern Save data_02104e6c;
extern char data_ov004_02291388[];
extern int func_0202bfd4(int);
extern void func_0202ba40(int, int);
extern void func_0202bbd0(int, int);
extern char *func_0202c06c(int id);
extern int func_ov004_021d86ac(void *, char *, int);
extern int func_0200886c(void);
extern void func_ov004_021d0088(int);
extern void func_ov004_021cfb0c(int, int);
void func_ov004_021d0eb8(int accept) {
    State *b = &data_ov004_0220b2a0;
    int side, i;
    if (accept) {
        int card = b->cards[1][b->selection[1]];
        data_02104e6c.balance -= func_0202bfd4(card) * 7 / 10;
        func_0202ba40(card, 1);
        func_0202bbd0(card, 1);
        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0xe8), 1);
        func_0200886c();
        func_ov004_021d0088(0);
        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0x101), 1);
        b->count[0]--;
        b->count[1]--;
        for (side = 0; side < 2; side++) {
            /* b->count[side] (offset 0x3c0c); the member form does not match. */
            for (i = b->selection[side]; i < ((int *)b + side)[0xf03]; i++) {
                /* &b->cards[side][i] (offset 0x3c14); the member form does not match. */
                int *slot = (int *)((int (*)[10])b + side) + (unsigned int)i + 0xf05;
                slot[0] = slot[1];
                func_ov004_021cfb0c(i + side * 10, slot[0]);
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
