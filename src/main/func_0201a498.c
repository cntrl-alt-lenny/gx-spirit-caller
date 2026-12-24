typedef struct {
    unsigned int low : 10;
    unsigned int active : 1;
    unsigned int high : 21;
} Flags;

typedef struct {
    char pad[0x8f8];
    Flags flags;
} SystemWork;

extern char *GetSystemWork(void);
extern int SysWork_GetWeekday(void);
extern int func_0201a454(int arg);
extern void Mail_SendSpecial(int a0);

int func_0201a498(void) {
    SystemWork *work = (SystemWork *)GetSystemWork();
    int result;
    result = func_0201a454(SysWork_GetWeekday());
    if (result != 0) {
        if (work->flags.active == 0) {
            work->flags.active = 1;
            Mail_SendSpecial(5);
        }
    }
    return result;
}

