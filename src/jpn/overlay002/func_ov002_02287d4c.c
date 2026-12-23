struct Self { unsigned short f0; unsigned short bit0:1; unsigned short rest:15; };
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a0[];
extern int func_ov002_021c3a04(int arg0, int arg1);
extern int func_ov002_021bbc34(int self, int arg2);
int func_ov002_02287d4c(struct Self *self) {
    int bit = self->bit0;
    int other = 1 - bit;
    int off = bit & 1;
    off *= 0x868;
    other = (other & 1) * 0x868;
    unsigned int value = *(unsigned int *)(data_ov002_022cf09c + off);
    unsigned int count = *(unsigned int *)(data_ov002_022cf0a0 + other);
    if (value < 5) {
        if (*(unsigned int *)(data_ov002_022cf09c + other) > value) return 1;
    }
    if (count >= *(unsigned int *)(data_ov002_022cf09c + other)) return 0;
    if (count >= *(unsigned int *)(data_ov002_022cf0a0 + off)) return 0;
    if (count != 0) {
        if (func_ov002_021c3a04(bit, 0x12f9) != 0 || func_ov002_021bbc34(self->bit0, 0x12f9) != 0) return 0;
    }
    return 1;
}


