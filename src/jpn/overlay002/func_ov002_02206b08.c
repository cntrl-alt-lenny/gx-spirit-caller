struct S02206bf8 {
    unsigned short id;
    unsigned short b0 : 1;
    unsigned short _r : 15;
};

extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern int func_ov002_021bbb78(int player, int attr);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_02253600(int a, int b, int c);

int func_ov002_02206b08(struct S02206bf8 *self) {
    unsigned int i;
    if (!func_ov002_021bbb78(self->b0, 0x12)) return 0;
    if (!func_ov002_021ca1d8(self->b0)) return 0;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf098 + (self->b0 & 1) * 0x868) > i) {
        do {
            if (func_ov002_02253600(self->b0, self->id, i)) return 1;
            i++;
        } while (i < *(unsigned int *)(data_ov002_022cf08c + (self->b0 & 1) * 0x868 + 0xc));
    }
    return 0;
}
