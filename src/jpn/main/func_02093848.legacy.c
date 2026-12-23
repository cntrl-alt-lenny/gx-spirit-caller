extern unsigned short data_021a6610;
extern void func_02096134(void *);
extern int func_02096318(int, int);
extern void func_02096340(int, int);
extern void func_02093804(int, unsigned int);
void func_02093848(void) {
    if (data_021a6610) return;
    data_021a6610 = 1;
    func_02096134(&data_021a6610);
    while (!func_02096318(12, 1)) {}
    func_02096340(12, (int)func_02093804);
}
