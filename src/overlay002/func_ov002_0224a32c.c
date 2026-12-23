extern char data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int area, int index);
struct Ov002Slot418 {
    unsigned id : 13;
    unsigned _p0 : 5;
    unsigned f18 : 1;
    unsigned _p1 : 1;
    unsigned f20 : 1;
    unsigned _pad : 11;
};
void func_ov002_0224a32c(int player) {
    unsigned int idx = 0;
    struct Ov002Slot418 *row;

    if (*(unsigned int *)(data_ov002_022cf180 + (player & 1) * 0x868) > idx) {
        row = (struct Ov002Slot418 *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x418);
        do {
            if (func_0202b878(row->id) == 0x16 && row->f18 && !row->f20) {
                func_ov002_02253458(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x14));
    }
}
