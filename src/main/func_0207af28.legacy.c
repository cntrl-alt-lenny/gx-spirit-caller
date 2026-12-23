typedef struct { char pad[0x226b]; unsigned char flag; } State;
extern State *data_021a088c;
extern int func_02079e78();
typedef struct Callback Callback;
extern int func_0209f030(void (*callback)(Callback *));
extern void func_0207b038(int a0);
extern int func_0207b13c(int a, int b, int c, int d);

int func_0207af28(void) {
    int r = data_021a088c->flag;
    if (r != 0)
        return r;
    data_021a088c->flag = 1;
    r = func_0209f030((void (*)(Callback *))func_02079e78);
    if (r == 2)
        return r;
    func_0207b038(0xb);
    return func_0207b13c(7, 0, 0, 0x610);
}
