typedef struct {
    char unk_0[0x40];
    int state;
    char unk_44[0xc];
    unsigned short unk_50;
    unsigned short unk_52;
} Ov004State;

extern Ov004State *data_ov004_02293c68;

/* unprototyped: the original passes only the callback; the definition takes four arguments */
extern int func_0209ee10();
extern void func_ov004_021fc864(void *arg);
extern void func_ov004_021fcc10(int a);

int func_ov004_021fca10(void) {
    int result;

    if ((unsigned int)(data_ov004_02293c68->state - 4) <= 2) {
        return 1;
    }
    result = func_0209ee10(func_ov004_021fc864);
    if (result != 2) {
        func_ov004_021fcc10(result);
        return 0;
    }
    data_ov004_02293c68->unk_50 = 0;
    data_ov004_02293c68->unk_52 = 1;
    return 1;
}
