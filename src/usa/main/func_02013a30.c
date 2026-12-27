/* func_02013a30: if state[0x91c] > 2 (unsigned) bail; else require
 * SysWork_GetPlace()==0x6a and SysWork_GetDuelist()==4, then OR bit 0x100 into
 * state[0x8f8]. */
extern char *GetSystemWork(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);

void func_02013a30(void) {
    char *s = GetSystemWork();

    if (*(unsigned int *)(s + 0x91c) > 2) {
        return;
    }
    if (SysWork_GetPlace() != 0x6a) {
        return;
    }
    if (SysWork_GetDuelist() != 4) {
        return;
    }
    *(int *)(s + 0x8f8) |= 0x100;
}
