extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf09c[];
extern void func_ov002_02253370(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned rest:19; };
void func_ov002_0224a530(int player, int unused, int card) {
    int off = (player & 1) * 0x868;
    unsigned idx = 0;
    if (*(unsigned *)(data_ov002_022cf098 + off) > idx) {
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + off + 0x120);
        char *base = data_ov002_022cf08c + off;
        do {
            if (card == row->id) func_ov002_02253370(player, 11, idx);
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0xc));
    }
    idx = 0;
    if (*(unsigned *)(data_ov002_022cf09c + off) > idx) {
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + off + 0x260);
        char *base = data_ov002_022cf08c + off;
        do {
            if (card == row->id) func_ov002_02253370(player, 13, idx);
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x10));
    }
}
