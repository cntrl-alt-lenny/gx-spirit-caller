extern int func_0202e1e0(int x);
extern int func_0202ed3c(int a0);
extern int func_ov002_021c3304(int player, int side, int index);
extern void func_ov002_02253370(int player, int kind, int index);
extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022cf0a0[];
struct Slot {
    unsigned int id:13;
    unsigned int pad:6;
    unsigned int active:1;
    unsigned int disabled:1;
    unsigned int rest:11;
};
void func_ov002_02252158(int player) {
    unsigned int i;
    struct Slot *row2;
    char *base2;
    struct Slot *row;
    char *base;
    int other;
    unsigned int j;
    int side = player & 1;
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf0a0 + side * 0x868);
    i = 0;
    if (i < count) {
        row = (struct Slot *)(data_ov002_022cf08c + side * 0x868 + 0x418);
        base = data_ov002_022cf08c + side * 0x868;
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202ed3c(id) != 0 && row->disabled == 0 && row->active != 0 && func_ov002_021c3304(player, player, i) != 0) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    other = 1 - player;
    side = other & 1;
    count = *(unsigned int *)((char *)data_ov002_022cf0a0 + side * 0x868);
    j = 0;
    if (j < count) {
        base2 = data_ov002_022cf08c + side * 0x868;
        row2 = (struct Slot *)(base2 + 0x418);
        do {
            int id = row2->id;
            if (func_0202e1e0(id) != 0 && func_0202ed3c(id) != 0 && row2->disabled == 0 && row2->active != 0 && func_ov002_021c3304(player, other, j) != 0) {
                func_ov002_02253370(other, 14, j);
            }
            j++;
            row2++;
        } while (j < *(unsigned int *)(base2 + 0x14));
    }
}





