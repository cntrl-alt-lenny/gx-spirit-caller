extern int func_0202e1e0(int x);
extern int func_0202ed3c(int a0);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
struct SideCount { unsigned int count; char pad[0x864]; };
extern struct SideCount data_ov002_022cf0a0[];
struct Slot { unsigned int id:13; unsigned int rest:19; };
void func_ov002_02252008(int player, int excluded) {
    unsigned int offset;
    unsigned int i;
    struct Slot *row;
    char *base;
    offset = (player & 1) * 0x868;
    unsigned int count = data_ov002_022cf0a0[player & 1].count;
    i = 0;
    if (i < count) {
        base = data_ov002_022cf08c + offset;
        row = (struct Slot *)(base + 0x418);
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202ed3c(id) != 0 && id != excluded && func_ov002_021c3304(player, player, i) != 0) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}







