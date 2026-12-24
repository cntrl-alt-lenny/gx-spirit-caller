extern char data_020b5a8c[];
extern char *GetSystemWork(void);
extern int Duelist_GetDuelCount(void *o);
extern int Spirit_GetEffect(int v);

int func_020198b8(void *arg0) {
    int value;
    int result;
    char *entry;
    GetSystemWork();
    entry = data_020b5a8c + (int)arg0 * 7;
    value = (signed char)entry[5];
    if (value + (Duelist_GetDuelCount(arg0) >> 1) > 30) {
        value = 30;
    } else {
        value += Duelist_GetDuelCount(arg0) >> 1;
    }
    result = Spirit_GetEffect(10);
    result += value;
    return result;
}


