extern char *data_0219da0c;
extern int func_02045230(void);
extern void *func_0204681c(int key);
/* Original passes only r0; the C thunk definition has four parameters. */
extern int func_020624e8();

int func_02046ad0(int key) {
    void *entry;
    if (data_0219da0c == 0 || func_02045230() != 0 ||
        (*(int *)(data_0219da0c + 0x24) != 5 &&
         *(int *)(data_0219da0c + 0x24) != 6)) return -1;
    entry = func_0204681c(key);
    if (entry == 0) return -2;
    func_020624e8((int)entry);
    return 0;
}
