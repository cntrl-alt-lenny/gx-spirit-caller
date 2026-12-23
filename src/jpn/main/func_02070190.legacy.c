/* func_02070190: poll loop; waits up to 0x17 ticks (48-bit timer >> 16)
 * while the callback at data_0219ee34 stays non-zero. */
extern int (*data_0219ee04)(void);
extern int (*data_0219ee34)(void);
extern int data_0219ee3c;
extern unsigned char data_0219ede4;
extern void func_02073650(int a);
extern void func_02091680(int n);
extern void func_020743b0(int n);
extern unsigned long long func_02092fc8(void);

void func_02070190(void) {
    unsigned int t0;

    data_0219ee04();
    if (data_0219ee3c == 0) {
        return;
    }
    func_02073650(data_0219ee3c);
    func_02091680(100);
    func_02073650(data_0219ee3c);
    t0 = (unsigned int)(func_02092fc8() >> 16);
    while (data_0219ee34() != 0 && (int)((unsigned int)(func_02092fc8() >> 16) - t0) < 0x17) {
        if (data_0219ede4 != 0) {
            func_020743b0(4);
            return;
        }
        func_02091680(100);
    }
}
