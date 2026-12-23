typedef struct { char pad[0x226b]; unsigned char flag; } State;
extern State *data_021a07ac;
extern int func_02079d90();
typedef struct Callback Callback;
extern int func_0209ef3c(void (*callback)(Callback *));
extern void func_0207af50(int a0);
extern int func_0207b054(int a, int b, int c, int d);

int func_0207ae40(void) {
    int r = data_021a07ac->flag;
    if (r != 0)
        return r;
    data_021a07ac->flag = 1;
    r = func_0209ef3c((void (*)(Callback *))func_02079d90);
    if (r == 2)
        return r;
    func_0207af50(0xb);
    return func_0207b054(7, 0, 0, 0x610);
}
