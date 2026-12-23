typedef struct {
    int f0;
    int f4;
    void *buf_a;
    void *buf_b;
    void *fn_a;
    void *fn_b;
    void *fn_c;
} Desc;

extern Desc data_021025ac;
extern void func_0209927c(void);
extern void func_02099478(void);
extern void func_020995d4(void);
extern void func_02099624(int a0, int a1, int a2, int a3, int a4, Desc *desc);

void func_020991e4(int a0, int a1, int a2, int a3, int a4) {
    char small[0x14];
    Desc desc;
    char large[0x68];
    desc = data_021025ac;
    desc.buf_a = large;
    desc.buf_b = small;
    desc.fn_a = func_020995d4;
    desc.fn_b = func_02099478;
    desc.fn_c = func_0209927c;
    func_02099624(a0, a1, a2, a3, a4, &desc);
}
