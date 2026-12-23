typedef struct Slot {
    unsigned int id : 13;
    unsigned int rest : 19;
} Slot;
extern unsigned char data_ov002_022cf08c[];
extern unsigned char data_ov002_022cf09c[];
extern int func_0202e5b8(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224d7cc(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = *(unsigned int *)(data_ov002_022cf09c + side * 0x868);
    if (count > idx) {
        Slot *row = (Slot *)(data_ov002_022cf08c + side * 0x868 + 0x260);
        unsigned char *base = data_ov002_022cf08c + side * 0x868;
        do {
            if (func_0202e5b8(row->id)) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
