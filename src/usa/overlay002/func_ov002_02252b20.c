struct Ov002Slot { unsigned int id : 13; };
extern char data_ov002_022cf08c[];
extern int data_ov002_022cf0a0[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02252b20(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf0a0 + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)(data_ov002_022cf08c + b0 * 0x868 + 0x418);
        char *base = data_ov002_022cf08c + b0 * 0x868;
        do {
            int id = row->id;
            if (func_0202b824(id) == 1 && (int)func_0202b854(id) <= 3) {
                func_ov002_02253370(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
