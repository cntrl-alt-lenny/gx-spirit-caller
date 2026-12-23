struct Card { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x10];
    unsigned int count;
    char pad14[0x24c];
    struct Card cards[386];
};

extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224f7a0(int player) {
    unsigned int i;
    struct Card *row;
    struct Player *p;

    i = 0;
    if (*(unsigned int *)(data_ov002_022cf17c + (player & 1) * 0x868) <= i)
        return;
    p = &data_ov002_022cf16c[player & 1];
    row = p->cards;
    do {
        if (func_0202b878(row->id) == 6) {
            func_ov002_02253458(player, 13, i);
        }
        i++;
        row++;
    } while (i < p->count);
}
