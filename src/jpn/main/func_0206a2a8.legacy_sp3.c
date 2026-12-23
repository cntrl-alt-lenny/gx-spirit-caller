typedef struct {
    int f0;
    unsigned short f4;
    char _6[2];
    int f8;
    unsigned short fc;
    char _e[2];
    int f10;
    unsigned char f14, f15;
    char _16[2];
    void *table;
    int f1c, f20;
} rec_020684c8_t;
typedef struct {
    char pad0[4];
    int field_4;
    char pad1[0x480];
    void (*callback)(void *, int, int, int);
    char pad2[8];
    int field_494;
} T_0206b7d8;
extern int func_0206a8e4(int a0);
extern int func_0206a73c(T_0206b7d8 *, unsigned char *, int);
extern int func_0206a84c(signed char *s, int n);
extern int func_020a734c(unsigned char *p0, unsigned char *p1, int count);
extern void func_0206a6b0(T_0206b7d8 *, unsigned char *, int, int *, unsigned short *);
extern rec_020684c8_t *func_02068454(int unused, int a, unsigned short b);
extern int func_0206840c(int arg);
extern int func_0206a3d8(T_0206b7d8 *, rec_020684c8_t *, unsigned char *, int, int);
extern void func_0206b764(T_0206b7d8 *p, int a1);
extern unsigned char data_02101cec[];
int func_0206a2a8(T_0206b7d8 *ctx, unsigned char *s, int n) {
    int size, flags;
    int value;
    unsigned short kind;
    rec_020684c8_t *rec;
    int result;
    if (n < 1) return 0;
    flags = *s;
    size = func_0206a8e4(flags);
    if (n < size) return 0;
    if (flags & 0x40) {
        if (func_0206a73c(ctx, s + size, n - size) == 0) return 0;
    }
    if (flags & 0x80) {
        if (func_0206a84c((signed char *)(s + size), n - size) == 0) return 0;
    }
    if (func_020a734c(s + 1, data_02101cec, 4) == 0) return -1;
    func_0206a6b0(ctx, s, n, &value, &kind);
    rec = func_02068454((int)ctx, value, kind);
    if (func_0206840c((int)rec) != 0) return -2;
    result = func_0206a3d8(ctx, rec, s, n, 1);
    func_0206b764(ctx, (int)rec);
    return result;
}

