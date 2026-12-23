/* func_02013a30: if state[0x91c] > 2 (unsigned) bail; else require
 * func_02019630()==0x6a and func_02019668()==4, then OR bit 0x100 into
 * state[0x8f8]. */

extern char *GetSystemWork(void);
extern int func_02019630(void);
extern int func_02019668(void);

void func_02013a30(void) {
    char *s = GetSystemWork();
    if (*(unsigned int *)(s + 0x91c) > 2) return;
    if (func_02019630() != 0x6a) return;
    if (func_02019668() != 4) return;
    *(int *)(s + 0x8f8) |= 0x100;
}
