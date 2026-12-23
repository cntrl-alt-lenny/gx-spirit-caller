/* func_02013a64: if state[0x91c] > 2 (unsigned) bail; else require
 * func_02019664()==0x6a and func_0201969c()==4, then OR bit 0x100 into
 * state[0x8f8]. */

extern char *GetSystemWork(void);
extern int func_02019664(void);
extern int func_0201969c(void);

void func_02013a64(void) {
    char *s = GetSystemWork();
    if (*(unsigned int *)(s + 0x91c) > 2) return;
    if (func_02019664() != 0x6a) return;
    if (func_0201969c() != 4) return;
    *(int *)(s + 0x8f8) |= 0x100;
}
