extern void func_02070e5c(void);
extern void func_02070f00(void);
extern void func_02070e90(int a0, int a1, int a2);
extern void func_02070e3c(void);
extern int func_0206f9d4(int mode);
extern int func_0206f614(int a, int b);
extern int data_0219ee0c;
extern unsigned int data_0219ee38;
extern unsigned int data_0219ee24;

int func_0206f488(unsigned int *out, int mode) {
    int result;
    int i;
    unsigned int value;
    func_02070e5c();
    func_02070f00();
    if (mode == 1)
        func_02070e90(0x44, 0x43, data_0219ee0c);
    else
        func_02070e90(0x44, 0x43, -1);
    i = 0;
    do {
        result = func_0206f614(func_0206f9d4(mode), i);
        if (result != 0) break;
        i++;
    } while (i < 4);
    func_02070e3c();
    if (result == 2) {
        *out = data_0219ee38 >> 1;
        data_0219ee24 = (data_0219ee38 * 3) >> 3;
        return 1;
    }
    *out = data_0219ee24 = value = data_0219ee24 >> 1;
    switch (mode) {
    case 1:
        if (value < 60) {
            *out = 1;
            data_0219ee24 = data_0219ee38 >> 3;
        }
        break;
    case 2:
        if (value < 60) *out = 1;
        break;
    }
    return 0;
}

