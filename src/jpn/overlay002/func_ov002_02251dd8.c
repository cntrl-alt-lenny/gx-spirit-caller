struct Slot { unsigned id : 13; };
struct Count { unsigned count; char pad[0x864]; };
extern struct Count data_ov002_022cf0a4[];
extern char data_ov002_022cf08c[];
extern int func_0202f394(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_0223ba38(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251dd8(int player) {
    unsigned i;
    char *p;
    char *base;
    i = 0;
    if (i < data_ov002_022cf0a4[player & 1].count) {
        base = data_ov002_022cf08c + (player & 1) * 0x868;
        p = base + 0x3a0;
        do {
            int id = ((struct Slot *)p)->id;
            if (func_0202f394(id) != 0 &&
                func_ov002_021ca310(player, id) != 0 &&
                func_ov002_0223ba38(player, id) != 0)
                func_ov002_02253370(player, 12, i);
            i++;
            p += 4;
        } while (i < *(unsigned *)(base + 0x18));
    }
}
