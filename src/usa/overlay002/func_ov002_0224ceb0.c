extern char data_ov002_022cf08c[];
extern int data_ov002_022cf09c[];
extern int func_0202e1e0(int x);
extern int func_0202e3d8(int x);
extern unsigned int func_0202b854(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Ov002Slot { unsigned int id : 13; };
void func_ov002_0224ceb0(int player, int unused, unsigned int limit) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf09c + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)(data_ov002_022cf08c + b0 * 0x868 + 0x260);
        char *base = data_ov002_022cf08c + b0 * 0x868;
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202e3d8(id) != 0 && func_0202b854(id) < limit) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
