/* MapPlace_GetOpenNow: build a clear-mask from two helper calls (unless gated), then
 * AND it out of the system-work flag word at +0x8f4 and return the result.
 *   sys = GetSystemWork();          (bound in r5)
 *   mask = 0;                        (r4)
 *   if (SysWork_GetPartOfDay() != 2) {
 *       mask  = MapPlace_GetBit(0xc);
 *       mask |= MapPlace_GetBit(8);
 *   }
 *   return *(int*)(sys+0x8f4) & ~mask;
 */

extern char *GetSystemWork(void);
extern int   SysWork_GetPartOfDay(void);
extern int   MapPlace_GetBit(int);

int MapPlace_GetOpenNow(void) {
    char *sys;
    int mask;
    sys = GetSystemWork();
    mask = 0;
    if (SysWork_GetPartOfDay() != 2) {
        mask = MapPlace_GetBit(0xc);
        mask |= MapPlace_GetBit(8);
    }
    return *(int *)(sys + 0x8f4) & ~mask;
}
