typedef struct {
    unsigned int tag;
    unsigned short param;
} Packed;
extern void *func_02005d90(int a, int b);
extern void func_020943b0(const void *src, void *dst, int size);
extern void func_ov008_021ab3a4(int x, int y, int row, int col, int cell, int scale, int priority, int mode);
void func_ov008_021ac638(int x, int y, int value, int variant) {
    func_ov008_021ab3a4(x, y, 0, 0, variant + 0x19, 2, 0x400, 0);
    x += 15;
    {
        unsigned int row = (unsigned char)(y + 1);
        int base = variant * 10 + 0x242;
        Packed p;
        do {
            p.tag = (((unsigned int)x << 23) >> 7) | row;
            p.param = value % 10 + base;
            func_020943b0(&p, func_02005d90(2, 0), 8);
            value /= 10;
            x -= 5;
        } while (value > 0);
    }
}

