/* SysWork_GetWeekdayAfter: (x + SysWork_GetDay(x)) mod 7 — magic-number divide. */

extern int SysWork_GetDay(void);

int SysWork_GetWeekdayAfter(int x) {
    int y = x + SysWork_GetDay();
    return y % 7;
}
