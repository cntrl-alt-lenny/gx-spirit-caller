extern unsigned int func_0202b824(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

struct Slot { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    struct Slot slots[0x114];
};
extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];

void func_ov002_0224a1a4(int player) {
    unsigned int i = 0;
    struct Slot *row;
    struct Player *p;
    if (*(unsigned int *)(data_ov002_022cf0a0 + (player & 1) * 0x868) > i) {
        p = &data_ov002_022cf08c[player & 1];
        row = p->slots;
        do {
            if (func_0202b824(row->id) == 0xb) {
                if (func_ov002_021c3304(player, player, i) != 0) {
                    func_ov002_02253370(player, 14, i);
                }
            }
            i++;
            row++;
        } while (i < p->count);
    }
}
