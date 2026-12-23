struct Slot { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x10];
    unsigned count;
    char pad14[0x24c];
    struct Slot cards[0x182];
};

extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern unsigned int func_0202b824(int);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224a60c(int player) {
    unsigned idx = 0;
    if (*(unsigned *)(data_ov002_022cf09c + (player & 1) * 0x868) > idx) {
        struct Slot *row = data_ov002_022cf08c[player & 1].cards;
        struct Player *p = &data_ov002_022cf08c[player & 1];
        do {
            if (func_0202b824(row->id) == 0x16) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < p->count);
    }
}
