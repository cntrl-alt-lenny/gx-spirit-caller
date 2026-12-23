extern char data_020b5a8c[];
extern char *GetSystemWork(void);
extern int func_020195d0(void *o);
extern int func_0201a13c(int v);

int func_020198b8(void *arg0) {
    int value;
    int result;
    char *entry;
    GetSystemWork();
    entry = data_020b5a8c + (int)arg0 * 7;
    value = (signed char)entry[5];
    if (value + (func_020195d0(arg0) >> 1) > 30) {
        value = 30;
    } else {
        value += func_020195d0(arg0) >> 1;
    }
    result = func_0201a13c(10);
    result += value;
    return result;
}


