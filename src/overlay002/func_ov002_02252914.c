struct Ov002Slot { unsigned int id : 13; unsigned int rest : 19; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern int func_0202f46c(int x);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02252914(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)(data_ov002_022cf17c + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)(data_ov002_022cf16c + b0 * 0x868 + 0x260);
        char *base = data_ov002_022cf16c + b0 * 0x868;
        do {
            if (func_0202f46c(row->id) != 0) {
                func_ov002_02253458(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
