typedef struct {
    unsigned int f_0;
    char _pad4[0x19];
    unsigned char f_1d;
    char _pad1e[0xe];
    void (*f_2c)(int a, int b, int c); /* +0x2c */
    int f_30;                          /* +0x30 */
} State;

extern State *data_0219dc80;
extern void func_0204525c(int a0, int a1);
extern void func_02048ed4(void);

void func_0204931c(int a, int b) {
    if (data_0219dc80 == 0) {
        return;
    }
    if (a == 0) {
        return;
    }
    func_0204525c(a, b);
    if (data_0219dc80->f_0 != 0 && data_0219dc80->f_0 != 2) {
        data_0219dc80->f_2c(a, data_0219dc80->f_1d, data_0219dc80->f_30);
    }
    func_02048ed4();
}
