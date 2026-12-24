/* SysWork_GetPartOfDay: which of the three groups of Time_GetPartOfDay the current value of SysWork_GetTime is in. */
extern unsigned int SysWork_GetTime(void);
extern int Time_GetPartOfDay(int x);

int SysWork_GetPartOfDay(void) {
    return Time_GetPartOfDay(SysWork_GetTime());
}
