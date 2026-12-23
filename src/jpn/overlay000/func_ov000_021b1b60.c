struct State {
    char pad0[0x14];
    unsigned lowbyte : 8;
    unsigned : 24;
    int pad18;
    unsigned : 8;
    unsigned selection : 8;
    unsigned slot : 5;
    unsigned : 11;
};

struct SystemWork {
    char pad0[0x8e0];
    unsigned flag : 1;
    unsigned : 31;
};

extern char *func_02018b60(void);
extern int func_02013980(void);
extern void func_02018b00(int value);
extern char *GetSystemWork(void);
extern unsigned char data_ov000_021b56a4[][3];

int func_ov000_021b1b60(const int *args) {
    int column;

    ((struct State *)func_02018b60())->lowbyte = args[0];
    ((struct State *)func_02018b60())->slot = args[1];
    column = args[3];
    if (column == -1) {
        column = func_02013980();
    }
    ((struct State *)func_02018b60())->selection = data_ov000_021b56a4[args[2] - 1][column];
    func_02018b00(1);
    ((struct SystemWork *)GetSystemWork())->flag = 1;
    return 1;
}
