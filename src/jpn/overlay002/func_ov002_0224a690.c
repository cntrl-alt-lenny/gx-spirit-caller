extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a4[];
extern int func_0202e1e0(int x);
extern int func_020307b4(int a);
extern int func_02030b30(int a0);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int area, int index);
struct Slot { unsigned id:13; unsigned lo:1; unsigned pad:1; unsigned pad2:7; unsigned hi:8; unsigned pad3:2; };
void func_ov002_0224a690(int player) {
    int off = (player & 1) * 0x868;
    unsigned idx = 0;
    if (*(unsigned *)(data_ov002_022cf098 + off) > idx) {
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + off + 0x120);
        char *base = data_ov002_022cf08c + off;
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                func_ov002_02253370(player, 11, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0xc));
    }
    idx = 0;
    if (*(unsigned *)(data_ov002_022cf09c + off) > idx) {
        int id;
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + off + 0x260);
        char *base = data_ov002_022cf08c + off;
        do {
            id = row->id;
            if (func_0202e1e0(id) != 0 && func_ov002_021ca360(player, id) != 0) {
                if (func_ov002_021b3ef8(player, 11, 0x12a1, row->hi * 2 + row->lo) == 0) {
                    func_ov002_02253370(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x10));
    }
    idx = 0;
    if (*(unsigned *)(data_ov002_022cf0a4 + off) > idx) {
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + off + 0x3a0);
        char *base = data_ov002_022cf08c + off;
        do {
            int id = row->id;
            if (func_020307b4(id) != 0 && func_02030b30(id) != 0 && func_ov002_021ca310(player, id) != 0) {
                func_ov002_02253370(player, 12, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x18));
    }
}







