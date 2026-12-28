/* Advance the day and reset the clock. */
extern unsigned int SysWork_GetTime(void);
extern void SysWork_StartNewDay(void);
extern void SysWork_SetTime(unsigned int time);

void SysWork_StartDayAtTimeZero(void) {
    SysWork_GetTime();
    SysWork_StartNewDay();
    SysWork_SetTime(0);
}
