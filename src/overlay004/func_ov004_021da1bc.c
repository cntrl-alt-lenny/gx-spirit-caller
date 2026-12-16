typedef unsigned short u16;
typedef struct { char pad[0x50d8]; u16 rows[192]; } State;
extern State data_ov004_0220b500;
extern int func_0208e0a0(void);
extern void func_02094550(int *src, int *dst, unsigned int count);
static inline void copyRows(State *self, int idx) {
    int n, row;
    u16 *base;
    row = (idx * 0x30) % 256;
    if (row <= 0xd0) {
        base = (u16 *)func_0208e0a0();
        base += (row / 8) * 32;
        func_02094550((int *)self->rows, (int *)base, 0x180);
    } else {
        base = (u16 *)func_0208e0a0();
        n = 0x100 - row;
        base += (row / 8) * 32;
        func_02094550((int *)self->rows, (int *)base, ((n * 32) / 8) * 2);
        base = (u16 *)func_0208e0a0();
        func_02094550((int *)(self->rows + (n * 32) / 8), (int *)base, (((0x30 - n) * 32) / 8) * 2);
    }
}

void func_ov004_021da1bc(int idx, int pal) {
    State *self = &data_ov004_0220b500;
    int j, i, start;
    for (i = 0, start = 0; i < 6; i++, start += 32) {
        for (j = 0; j < 32; j++) {
            self->rows[start + j] = (self->rows[start + j] & 0xfff) | (pal << 12);
        }
    }
    copyRows(self, idx);
}
