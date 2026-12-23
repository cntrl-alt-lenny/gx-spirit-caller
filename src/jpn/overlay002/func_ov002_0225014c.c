extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf09c[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern int func_0202b8fc(int unused0);
extern int func_0202e1e0(int x);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int pad:8;
    unsigned int slot:8;
    unsigned int rest:2;
};
void func_ov002_0225014c(int player, int card) {
    int off = (player & 1) * 0x868;
    unsigned int i = 0;
    if (*(unsigned int *)((char *)data_ov002_022cf09c + off) > i) {
        int id;
        struct Entry *e = (struct Entry *)(data_ov002_022cf08c + off + 0x260);
        char *base = data_ov002_022cf08c + off;
        do {
            id = e->id;
            if (func_0202e1e0(id) != 0 &&
                func_0202b8fc(id) <= 0x5dc &&
                func_0202b83c(id) == func_0202b83c(card) &&
                func_0202b824(id) == func_0202b824(card) &&
                func_ov002_021ca360(player, id) != 0 &&
                func_ov002_021b3ef8(player, 11, 0x12a1, e->slot * 2 + e->flag) == 0) {
                func_ov002_02253370(player, 13, i);
            }
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}


