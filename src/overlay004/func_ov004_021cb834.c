typedef unsigned short u16;
typedef struct { char pad[0x50d8]; u16 tbl[192]; } S;
extern S data_ov004_0220b500;
extern int func_0208e0a0(void);
extern void func_02094550(int *src, int *dst, unsigned int count);
void func_ov004_021cb834(int a, int b) {
    S *s = &data_ov004_0220b500;
    int j, i, k;
    int v, n, m, dst;
    for (i = 0, k = 0; i < 6; i++) {
        for (j = 0; j < 32; j++) {
            s->tbl[k + j] = (s->tbl[k + j] & 0xfff) | (b << 12);
        }
        k += 32;
    }
    v = (a * 0x30) % 256;
    if (v <= 0xd0) {
        dst = func_0208e0a0() + (v / 8) * 64;
        func_02094550((int *)s->tbl, (int *)dst, 0x180);
        return;
    }
    dst = func_0208e0a0() + (v / 8) * 64;
    n = 256 - v;
    m = (n * 32) / 8;
    func_02094550((int *)s->tbl, (int *)dst, m * 2);
    func_02094550((int *)(s->tbl + m), (int *)func_0208e0a0(), ((48 - n) * 32 / 8) * 2);
}
