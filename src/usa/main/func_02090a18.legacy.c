typedef void (*Callback_020909d0)(void);
extern int func_020908e8(unsigned int, void *, Callback_020909d0, int);
extern void WaitByLoop(int);
int func_02090a18(int a, int b, int c, int d) {
    int result = func_020908e8(a, (void *)b, (Callback_020909d0)c, d);
    if (result <= 0) return result;
    do {
        WaitByLoop(0x400);
        result = func_020908e8(a, (void *)b, (Callback_020909d0)c, d);
    } while (result > 0);
    return result;
}
