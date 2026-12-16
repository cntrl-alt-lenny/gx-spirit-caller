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

extern char *func_02018b94(void);
/* The forwarder leaves the int result of func_0201397c in r0. */
extern int func_020139b4(void);
extern void func_02018b34(int value);
extern char *GetSystemWork(void);
extern unsigned char data_ov000_021b5798[][3];

int func_ov000_021b1c4c(const int *args) {
    int column;

    ((struct State *)func_02018b94())->lowbyte = args[0];
    ((struct State *)func_02018b94())->slot = args[1];
    column = args[3];
    if (column == -1) {
        column = func_020139b4();
    }
    ((struct State *)func_02018b94())->selection = data_ov000_021b5798[args[2] - 1][column];
    func_02018b34(1);
    ((struct SystemWork *)GetSystemWork())->flag = 1;
    return 1;
}
