struct Slot { unsigned int id : 13; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a4[];
extern unsigned int func_0202b824(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_0223c828(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);
extern void func_ov002_0224fa70(int player, int unused, int mode);
void func_ov002_0224fbec(int player, int unused, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        if (i < *(unsigned int *)(data_ov002_022cf0a4 + (player & 1) * 0x868)) {
            struct Slot *row = (struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x3a0);
            char *base = data_ov002_022cf08c + (player & 1) * 0x868;
            do {
                int id = row->id;
                if (func_0202b824(id) == 1 && func_ov002_021ca310(player, id) != 0 && func_ov002_0223c828(player, id) != 0) {
                    func_ov002_02253370(player, 12, i);
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(base + 0x18));
        }
    } else {
        func_ov002_0224fa70(player, unused, mode);
    }
}
