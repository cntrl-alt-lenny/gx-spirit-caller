struct Ov002Self;
struct Ov002Slot { unsigned int id : 13; char pad[16]; };
struct Ov002Row { char pad[0x30]; struct Ov002Slot slots[11]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0cc[];
extern char data_ov002_022cf0c4[];
extern unsigned int func_0202b824(int id);
extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021c1e10(struct Ov002Self *, int, int);
extern int func_ov002_021c1fa4(struct Ov002Self *, int, int, int);
int func_ov002_021e74b8(struct Ov002Self *self, int player, int idx) {
    unsigned int id;
    int row = (player & 1) * 0x868;
    int slot = idx * 20;
    id = ((struct Ov002Row *)(data_ov002_022cf08c + row))->slots[idx].id;
    if (id == 0) return 0;
    if (idx < 5) {
        if (func_ov002_021b8eec(player, idx) == 0) return 0;
    }
    if (idx == 10) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0) return 0;
    if ((*(unsigned int *)(data_ov002_022cf0cc + row + slot) >> 9) & 1) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + row + slot) != 0) {
        return func_0202b824(id) == 0x17;
    }
    return 1;
}






