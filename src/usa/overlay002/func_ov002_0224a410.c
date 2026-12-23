extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern int func_0202e1e0(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned rest:19; };
struct Count { unsigned n; char pad[0x864]; };
void func_ov002_0224a410(int player) {
    unsigned idx = 0;
    if (((struct Count *)data_ov002_022cf0a0)[player & 1].n > idx) {
        int off = (player & 1) * 0x868;
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + off + 0x418);
        char *base = data_ov002_022cf08c + off;
        do {
            if (func_0202e1e0(row->id)) func_ov002_02253370(player, 14, idx);
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x14));
    }
}
