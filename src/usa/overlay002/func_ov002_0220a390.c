typedef unsigned short u16;
struct Card {
    u16 id;
    u16 player:1;
    u16 row:5;
    u16 rest:10;
    u16 f4;
    u16 low:8;
    u16 high:8;
};
extern int func_ov002_021c22cc(unsigned int bit, unsigned int row);
extern int func_ov002_022576f4(void *self);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_0223f5dc(void *self);
extern int func_ov002_02253600(void *self, int arg1, int arg2);
extern char data_ov002_022cf09c[];
int func_ov002_0220a390(struct Card *self) {
    int old;
    if (func_ov002_021c22cc(self->player, self->row) == 0) return 0;
    old = self->high;
    self->high = 0;
    if (func_ov002_022576f4(self) == 0) return 0;
    self->high = 1;
    if (func_ov002_022576f4(self) == 0) return 0;
    self->high = 2;
    if (func_ov002_022576f4(self) == 0) return 0;
    self->high = old;
    if (func_ov002_021ca1d8(self->player) == 0) return 0;
    if (*(int *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == 0) {
        if (func_ov002_02253600((void *)self->player, self->id, func_ov002_0223f5dc(self)) == 0) return 0;
    }
    return 2;
}

