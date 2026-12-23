typedef struct {
    unsigned int val : 13;
    unsigned int rest : 19;
} Bits;

extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021b9d20(int player, int idx);
extern int func_ov002_021b9d68(int player, int idx);
extern int func_ov002_021b9db0();
extern int func_ov002_021b9dc4();
extern int func_ov002_021b9dd8();

int func_ov002_021f2e20(void *self, int player, int idx) {
    int off;
    int o2;
    off = (player & 1) * 0x868;
    o2 = idx * 0x14;
    if (((Bits *)(data_ov002_022cf08c + off + 0x30 + o2))->val == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + o2) == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    if (func_ov002_021b9d20(player, idx) != 0)
        return 1;
    if (func_ov002_021b9d68(player, idx) != 0)
        return 1;
    if (func_ov002_021b9db0(player, idx) != 0)
        return 1;
    if (func_ov002_021b9dc4(player, idx) != 0)
        return 1;
    if (func_ov002_021b9dd8(player, idx) != 0)
        return 1;
    return 0;
}
