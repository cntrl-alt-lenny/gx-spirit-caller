extern char data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned lo:1; unsigned pad:8; unsigned hi:8; unsigned pad2:2; };
void func_ov002_02249f50(int player, int unused, unsigned card) {

    unsigned target;
    int idx;
    int id;
    char *base;
    int side = player & 1;

    struct Slot *row;
    idx = 0;
    if (*(unsigned *)((unsigned)data_ov002_022cf09c + side * 0x868) <= idx) return;
    {

        row = (struct Slot *)(data_ov002_022cf08c + side * 0x868 + 0x260);
        base = data_ov002_022cf08c + side * 0x868;


        do {

            id = row->id;
            if (func_0202b824(id) == 10 && (target = card + 1) == func_0202b854(id) && func_ov002_021ca360(player, id) != 0) {
                if (func_ov002_021b3ef8(player, 11, 0x12a1, row->hi * 2 + row->lo) == 0) {
                    func_ov002_02253370(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x10));
    }
}






