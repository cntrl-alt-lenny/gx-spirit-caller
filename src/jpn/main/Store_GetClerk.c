extern char *GetSystemWork(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTime(void);

int Store_GetClerk(void) {
    char *system = GetSystemWork();

    if (SysWork_IsWeekday() != 0) {
        if (SysWork_GetPartOfDay() < 2) {
            return 1;
        }
    } else {
        if (SysWork_GetTime() < 0xa8) {
            return 2;
        }
    }
    if ((unsigned int)((unsigned int) * (int *)(system + 0x900) << 7) >> 0x1f) {
        return 3;
    }
    return 0;
}
