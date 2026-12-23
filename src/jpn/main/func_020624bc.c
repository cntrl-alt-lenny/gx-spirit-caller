/* func_020624bc: tail-call func_02054344(p->_c, &func_020624d8, 0). */

extern int func_020624d8(void);
extern int func_02054344(int a, int (*b)(void), int c);

int func_020624bc(int *p) {
    return func_02054344(p[3], func_020624d8, 0);
}
