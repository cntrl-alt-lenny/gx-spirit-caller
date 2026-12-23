extern int func_020a9828(void);
extern char data_02100660[];

void func_02059ca8(char *out, int n) {
    int i;

    for (i = 0; i < n; i++) {
        out[i] = data_02100660[(unsigned int)func_020a9828() % 62];
    }
    out[i] = 0;
}
