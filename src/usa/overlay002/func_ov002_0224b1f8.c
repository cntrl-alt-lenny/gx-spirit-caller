extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Count { unsigned int count; char pad[0x864]; };
extern struct Count data_ov002_022cf0a0[];
extern char data_ov002_022cf08c[];
struct Slot { unsigned int id:13; unsigned int rest:19; };
void func_ov002_0224b1f8(int player, int unused, int kind) {
    int i = 0;
    int b0 = player & 1;
    int id;
    struct Slot *row;
    char *base;
    if (data_ov002_022cf0a0[b0].count <= i) return;
    base = data_ov002_022cf08c + 0x868 * b0;
    row = (struct Slot *)(base + 0x418);
    do {
        id = row->id;
        if (func_0202b824(id) == 17 && func_ov002_021c3304(player, player, i) != 0) {
            if (kind == ((int)func_0202b854(id) >= 6 ? 6 : (int)func_0202b854(id))) {
                func_ov002_02253370(player, 14, i);
            }
        }
        i++;
        row++;
    } while (i < *(unsigned int *)(base + 0x14));
}




