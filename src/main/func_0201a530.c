extern char data_02105f4c[];
extern char *GetSystemWork(void);
extern int func_0201a4dc(void);

int func_0201a530(void) {
    GetSystemWork();
    switch (func_0201a4dc()) {
    case 1:
        return *(unsigned int *)(data_02105f4c + 0x854) / 5000U;
    case 2:
    case 3:
        return *(unsigned int *)(data_02105f4c + 0x858) / 5000U;
    default:
        return 0;
    }
}
