struct Self0222d230 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad : 15;
};

struct Slot {
    unsigned int w[0x868 / 4];
};

extern char data_ov002_022ce1a8[];
extern char data_ov002_022d0d8c[];
extern struct Slot data_ov002_022cf08c[];
extern struct Slot data_ov002_022cf098[];
extern void func_ov002_0226ae88(int a, int b);
extern void func_ov002_021d70f0(int a, int b, int c);
extern int func_ov002_021e277c(int a);

int func_ov002_0222d140(struct Self0222d230 *self) {
    int v = *(int *)(data_ov002_022ce1a8 + 0x5a8);

    if (v == 0x7f) {
        goto handle_7f;
    }
    if (v == 0x80) {
        int q = 1 - self->b0;
        int p = q & 1;
        if (*(unsigned int *)((char *)data_ov002_022cf098 + p * 0x868) == 0) {
            return 0;
        }
        func_ov002_0226ae88(q, 0);
        return 0x7f;
    }
    goto out;
handle_7f:
    {
        int q = 1 - self->b0;
        int p = q & 1;
        unsigned short idx = *(unsigned short *)(data_ov002_022d0d8c + 0xb0);
        unsigned int w = *(unsigned int *)((char *)data_ov002_022cf08c + p * 0x868 + idx * 4 + 0x120);
        int bit = (w << 18) >> 31;
        func_ov002_021d70f0(q, idx, 1);
        func_ov002_021e277c(bit);
        return 0;
    }
out:
    return 0;
}
