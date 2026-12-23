extern int func_0202f578(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];

struct Slot { unsigned int id : 13; unsigned int rest : 19; };

void func_ov002_02252734(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = *(unsigned int *)(data_ov002_022cf17c + side * 0x868);
    if (count > idx) {
        struct Slot *row = (struct Slot *)(data_ov002_022cf16c + side * 0x868 + 0x260);
        char *base = data_ov002_022cf16c + side * 0x868;
        do {
            if (func_0202f578(row->id)) {
                func_ov002_02253458(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
