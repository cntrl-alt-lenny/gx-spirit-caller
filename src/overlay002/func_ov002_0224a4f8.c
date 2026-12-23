extern char data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern int func_0202e234(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned rest:19; };
struct Count { unsigned n; char pad[0x864]; };
void func_ov002_0224a4f8(int player) {
    unsigned idx = 0;
    if (((struct Count *)data_ov002_022cf180)[player & 1].n > idx) {
        int off = (player & 1) * 0x868;
        struct Slot *row = (struct Slot *)(data_ov002_022cf16c + off + 0x418);
        char *base = data_ov002_022cf16c + off;
        do {
            if (func_0202e234(row->id)) func_ov002_02253458(player, 14, idx);
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x14));
    }
}
