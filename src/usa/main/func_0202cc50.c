typedef struct {
    int f0, f4;
    char pad8[0xc];
    int f14;
    char pad18[0xc];
    int f24, f28, f2c;
    char pad30[0x38];
    int f68;
} State;
typedef struct { int f0; unsigned int mode : 3; unsigned int rest : 29; } Config;
extern State data_0219ac68;
extern Config data_02104e6c;
extern void func_02001d48(int arg);
extern int func_0201d460(int sel);
extern void func_0202cfa8(void);
extern void func_0202d140(int a);
extern void func_0202d184(int a);
extern void func_0202d504(void);
extern void func_02094410(int, int, int);
void func_0202cc50(int a) {
    if (data_0219ac68.f0 == 0) return;
    data_0219ac68.f24 = a > 0 ? 1 : 0;
    if (a == 1) a = 0;
    if (data_0219ac68.f24 == 0) {
        if (data_0219ac68.f4 != a) {
            func_02094410(0, func_0201d460(data_0219ac68.f68), 0xc0);
        }
        data_0219ac68.f4 = a;
        func_0202d184(0);
        return;
    }
    if (data_0219ac68.f4 == a && data_0219ac68.f2c == 0) return;
    func_02001d48(data_02104e6c.mode);
    switch (data_0219ac68.f28) {
    case 0:
    default:
        data_0219ac68.f4 = a;
        func_0202cfa8();
        func_0202d504();
        func_0202d140(0);
        break;
    case 1:
        data_0219ac68.f4 = a;
        func_0202cfa8();
        data_0219ac68.f4 = 0;
        func_0202d504();
        func_0202d140(0);
        data_0219ac68.f14 = 0;
        data_0219ac68.f4 = a;
        break;
    case 2:
        data_0219ac68.f4 = a;
        func_0202cfa8();
        func_0202d504();
        data_0219ac68.f4 = 0;
        func_0202d140(0);
        data_0219ac68.f14 = 0;
        data_0219ac68.f4 = a;
        break;
    }
    data_0219ac68.f2c = 0;
}
