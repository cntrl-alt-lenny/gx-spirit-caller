extern char *GetSystemWork(void);
extern int Duelist_GetDuelCount(void *);
extern int func_02019778(void *);

int func_020197ec(void *arg0) {
    GetSystemWork();
    if (Duelist_GetDuelCount(arg0) < 5) {
        goto ret0;
    }
    if (func_02019778(arg0) > 0) {
        return 1;
    }
ret0:
    return 0;
}
