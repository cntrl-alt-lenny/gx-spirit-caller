struct Slot { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x10];
    unsigned count;
    char pad14[0x24c];
    struct Slot cards[0x182];
};

extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern unsigned int func_0202b878(int);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224a6f4(int player) {
    unsigned idx = 0;
    if (*(unsigned *)(data_ov002_022cf17c + (player & 1) * 0x868) > idx) {
        struct Slot *row = data_ov002_022cf16c[player & 1].cards;
        struct Player *p = &data_ov002_022cf16c[player & 1];
        do {
            if (func_0202b878(row->id) == 0x16) {
                func_ov002_02253458(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < p->count);
    }
}
