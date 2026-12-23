typedef struct {
    int f0;
    char pad4[8];
    unsigned short fc;
    char pad_e[2];
    int f10;
    char pad14[0x30 - 0x14];
    unsigned short f30;
    unsigned short f32;
    unsigned short f34;
    unsigned short f36;
} State;

extern unsigned short data_021a82b0;
extern State data_021a82b4;
extern void func_02096134(void);
extern int func_02096318(int a0, int a1);
extern void func_02096340(int a0, void *cb);
extern void func_0209a440(void);

void func_0209a3b0(void) {
    if (data_021a82b0 != 0) {
        return;
    }
    data_021a82b0 = 1;
    func_02096134();
    data_021a82b4.f32 = 0;
    data_021a82b4.f36 = 0;
    data_021a82b4.fc = 0;
    data_021a82b4.f0 = 0;
    data_021a82b4.f10 = 0;
    data_021a82b4.f30 = 0;
    data_021a82b4.f34 = 0;
    while (func_02096318(6, 1) == 0) {
    }
    func_02096340(6, func_0209a440);
}
