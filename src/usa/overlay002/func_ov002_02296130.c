struct Entity {
    unsigned short id;
    unsigned short player : 1;
    unsigned short slot : 5;
    unsigned short rest : 10;
};
extern int func_ov002_02259e8c(int x);
extern int func_ov002_021be3c0(int player, int slot, int flag);
extern int func_ov002_021baf88(int id);
extern int func_ov002_021bbe70(int arg0);
extern char data_ov002_022cf08c[];

int func_ov002_02296130(struct Entity *self) {
    if (func_ov002_02259e8c(self->player) == 0) return 0;
    if (func_ov002_021be3c0(self->player, self->slot, 1) == 0) return 0;
    if (func_ov002_021baf88(0x17a6) != 0) return 0;
    if (func_ov002_021bbe70(1 - self->player) == 0) return 0;
    return *(int *)(data_ov002_022cf08c + ((1 - self->player) & 1) * 0x868) < 0x7d0;
}
