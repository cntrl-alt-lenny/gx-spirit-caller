extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
struct Slot { unsigned int id : 13; unsigned int rest : 19; };
void func_ov002_022526d0(int player, int unused, unsigned int limit) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = *(unsigned int *)(data_ov002_022cf09c + side * 0x868);
    if (count > idx) {
        struct Slot *row = (struct Slot *)(data_ov002_022cf08c + side * 0x868 + 0x260);
        char *base = data_ov002_022cf08c + side * 0x868;
        do {
            int id = row->id;
            if (func_0202b824(id) == 9) {
                if (func_0202b854(id) <= limit) {
                    if (func_ov002_021ca360(player, id) != 0) {
                        func_ov002_02253370(player, 13, idx);
                    }
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
