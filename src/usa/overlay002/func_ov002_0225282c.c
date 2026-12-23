struct Ov002Slot { unsigned int id : 13; unsigned int rest : 19; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern int func_0202f418(int x);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0225282c(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)(data_ov002_022cf09c + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)(data_ov002_022cf08c + b0 * 0x868 + 0x260);
        char *base = data_ov002_022cf08c + b0 * 0x868;
        do {
            if (func_0202f418(row->id) != 0) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
