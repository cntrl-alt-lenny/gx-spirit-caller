struct slot { unsigned int id : 13; unsigned int rest : 19; char pad[16]; };
struct bank { char pad[0x30]; struct slot slots[1]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_ov002_021b8eec(int a0, int a1);
int func_ov002_021f0d04(void *self, int player, int idx) {
    int offset = (player & 1) * 0x868;
    int row = idx * 20;
    unsigned int id = ((struct bank *)(data_ov002_022cf08c + offset))->slots[idx].id;
    if (idx < 5) {
        if (func_ov002_021b8eec(player, idx) == 0)
            return 0;
    }
    if (func_0202b824(id) != 0x17)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + offset + row) == 0)
        return 0;
    if (func_0202b86c(id) != 4)
        return 0;
    return ((*(unsigned int *)(data_ov002_022cf0cc + offset + row) >> 9) & 1) == 0;
}





