typedef struct {
    unsigned int tag;
    unsigned short param;
} Packed;

extern int func_02005d90(int a, int b);
extern void func_020943b0(void *buf, int handle, int count);

void func_ov008_021ab95c(int x, int y) {
    Packed p;
    int handle;
    int i;

    p.tag = (((unsigned int)(x - 1) << 23) >> 7) | (((unsigned int)(y - 1) & 0xff) | 0xc0000000);
    p.param = 0x26a;
    handle = func_02005d90(2, 0);
    func_020943b0(&p, handle, 8);

    for (i = 0; i < 2; i++) {
        p.tag = ((((unsigned int)y + 0x3f) & 0xff) | 0x4000 | 0x80000000) | (((unsigned int)(x - 1 + i * 32) << 23) >> 7);
        p.param = 0x27a + i * 2;
        handle = func_02005d90(2, 0);
        func_020943b0(&p, handle, 8);
    }
}
