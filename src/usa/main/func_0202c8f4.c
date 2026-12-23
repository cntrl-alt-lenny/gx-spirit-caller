typedef struct {
    int w0;
    int w4;
    int w8;
    int wc;
    char pad10[4];
    int w14;
    int w18;
    char pad1c[0x68 - 0x1c];
    int w68;
    int w6c;
} State;

extern State data_0219ac68;
extern void func_0202cc38(int a);
extern void func_0202c96c(int a);
extern int func_02034734(void);

void func_0202c8f4(int a, int b) {
    data_0219ac68.w68 = a;
    data_0219ac68.w6c = b;
    func_0202cc38(0);
    func_0202c96c(0);
    data_0219ac68.w4 = -1;
    data_0219ac68.w18 = 0;
    data_0219ac68.w14 = 0;
    data_0219ac68.wc = func_02034734() != 0 ? 0xf0 : 0x100;
}
