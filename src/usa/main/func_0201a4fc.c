/* GetSystemWork() called for side effect, result unused. */
extern char data_02105e6c[];
extern char *GetSystemWork(void);
extern int func_0201a4a8(void);

int func_0201a4fc(void) {
    GetSystemWork();
    switch (func_0201a4a8()) {
    case 1:
        return *(unsigned int *)(data_02105e6c + 0x854) / 5000U;
    case 2:
    case 3:
        return *(unsigned int *)(data_02105e6c + 0x858) / 5000U;
    default:
        return 0;
    }
}
