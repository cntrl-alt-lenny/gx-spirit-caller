typedef struct Slot {
    unsigned int id : 13;
    unsigned int rest : 19;
} Slot;
extern unsigned char data_ov002_022cf08c[];
extern unsigned char data_ov002_022cf0a0[];
extern int func_0202e1e0(int x);
extern int func_0202b8fc(int unused0);
extern int func_ov002_021b9048(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224d578(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = *(unsigned int *)(data_ov002_022cf0a0 + side * 0x868);
    if (count > idx) {
        int id;
        Slot *row = (Slot *)(data_ov002_022cf08c + side * 0x868 + 0x418);
        unsigned char *base = data_ov002_022cf08c + side * 0x868;
        do {
            id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202b8fc(id) <= 0x5dc && func_ov002_021b9048(id, 3) != 0) {
                func_ov002_02253370(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}

