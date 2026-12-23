typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 slot:5; u16 rest:10; };
extern int func_ov002_021bc7e8(int, int, int);
extern int func_ov002_021ff1c8(int unused_a, int b);
extern int func_ov002_021bc1a8(int, int);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_02253600(int player, int arg1, int arg2);
extern char data_ov002_022cf098[];
extern char data_ov002_022cf08c[];
int func_ov002_0220a238(struct Self *self) {
    unsigned int i;
    if (!func_ov002_021bc7e8(self->player, self->player, self->slot)) return 0;
    if (!func_ov002_021ff1c8((int)self, self->player)) {
        if (!func_ov002_021bc1a8(self->player, self->slot)) return 0;
    }
    if (!func_ov002_021ca1d8(self->player)) return 0;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf098 + (self->player & 1) * 0x868) > i) do {
        if (func_ov002_02253600(self->player, self->id, i)) return 1;
        i++;
    } while (i < *(unsigned int *)(data_ov002_022cf08c + (self->player & 1) * 0x868 + 0xc));
    return 0;
}



