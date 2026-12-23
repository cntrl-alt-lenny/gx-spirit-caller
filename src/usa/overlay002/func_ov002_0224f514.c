extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf09c[];
extern int func_0202ea74(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021c37e4(int player, int cat);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int type, int idx);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int unused:8;
    unsigned int category:8;
    unsigned int rest:2;
};
void func_ov002_0224f514(int player) {
    int offset = (player & 1) * 0x868;
    unsigned int i = 0;
    if (*(unsigned int *)(data_ov002_022cf098 + offset) > i) {
        int id;
        struct Entry *row;
        char *base = data_ov002_022cf08c + offset;
        row = (struct Entry *)(base + 0x120);
        do {
            id = row->id;
            if (func_0202ea74(id) != 0 &&
                func_ov002_021c37e4(player, row->category * 2 + row->flag) <= 4 &&
                func_ov002_021ca360(player, id) != 0) {
                func_ov002_02253370(player, 11, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0xc));
    }
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
        struct Entry *row;
        char *base = data_ov002_022cf08c + offset;
        int id;
        row = (struct Entry *)(base + 0x260);
        do {
            id = row->id;
            if (func_0202ea74(id) != 0 &&
                (int)func_0202b854(id) <= 4 &&
                func_ov002_021ca360(player, id) != 0) {
                func_ov002_02253370(player, 13, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}

