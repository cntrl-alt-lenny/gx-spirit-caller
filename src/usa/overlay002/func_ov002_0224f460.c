extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf0a0[];
extern int func_0202e1e0(int x);
extern int func_0202eeb4(int x);
extern int func_ov002_021c3304(int player, int other, int idx);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Entry { unsigned int id:13; };
void func_ov002_0224f460(int player) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf0a0[side].count;
    if (i < count) {
        int id;
        struct Entry *row;
        char *base = data_ov002_022cf08c + side * 0x868;
        row = (struct Entry *)(base + 0x418);
        do {
            id = row->id;
            if (func_0202e1e0(id) != 0 &&
                func_0202eeb4(id) != 0 &&
                func_ov002_021c3304(player, player, i) != 0) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}







