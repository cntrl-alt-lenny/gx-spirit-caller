typedef struct {
    char pad[0x24];
    unsigned int f24;
} Arg_02005240;

extern int data_02102b9c[];
extern void func_020033e0(void);
extern void func_02004ed8(Arg_02005240 *a0, int a1, int a2, int a3, int a4, int a5, void *fn);

void func_02005224(Arg_02005240 *a0, int a1, int a2, int a3, int a4, int a5) {
    data_02102b9c[4] = 0;
    data_02102b9c[2] = (a0->f24 << 11) >> 28;
    a0->f24 |= 0x10000;
    func_02004ed8(a0, a1, a2, a3, a4, a5, func_020033e0);
}
