typedef struct { char pad[0x226b]; unsigned char flag; } State;
extern State *data_021a088c;
extern int func_02079e78();
extern int func_0209f030(int a0);
extern void func_0207b038(int a0);
extern int func_0207b13c(int a, int b, int c, int d);

void func_0207af28(void) {
    if (data_021a088c->flag != 0)
        return;
    data_021a088c->flag = 1;
    if (func_0209f030((int)func_02079e78) == 2)
        return;
    func_0207b038(0xb);
    func_0207b13c(7, 0, 0, 0x610);
}
