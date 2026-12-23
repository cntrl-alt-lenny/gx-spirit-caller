extern char data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern unsigned int func_0202b824(int id);
extern int func_ov002_021c37e4(int player, int index);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int pad:8;
    unsigned int index:8;
    unsigned int tail:2;
};
void func_ov002_02250cb4(int player, int unused, int idx) {
    int off = (player & 1) * 0x868;
    struct Entry *entries = (struct Entry *)(off + (unsigned int)data_ov002_022cf08c + 0x120);
    int id = entries[idx].id;
    if (func_0202e1e0(id) == 0) return;
    if (func_0202b824(id) != 7) return;
    if (func_ov002_021c37e4(player, entries[idx].index * 2 + entries[idx].flag) > 2) return;
    if (func_ov002_021ca360(player, id) == 0) return;
    func_ov002_02253370(player, 11, idx);
}


