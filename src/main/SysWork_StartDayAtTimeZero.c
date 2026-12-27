/* Advance the day and reset the clock. */
extern int SysWork_GetTime(void);
extern void SysWork_StartNewDay(void);
extern void SysWork_SetTime(int time);

void SysWork_StartDayAtTimeZero(void) {
    SysWork_GetTime();
    SysWork_StartNewDay();
    SysWork_SetTime(0);
}
