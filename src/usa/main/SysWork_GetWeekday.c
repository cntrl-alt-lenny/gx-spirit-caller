/* SysWork_GetWeekday: thunk — `SysWork_GetWeekdayAfter` with r0 = 0. */

extern int SysWork_GetWeekdayAfter(int a);

int SysWork_GetWeekday(void) {
    return SysWork_GetWeekdayAfter(0);
}
