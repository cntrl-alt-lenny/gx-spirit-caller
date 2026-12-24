/* func_020624bc: tail-call func_02054344(p->_c, &func_020624d8, 0). */

extern void func_020624d8(int *p);
extern void func_02054344(int a, void (*b)(int *p), int c);

void func_020624bc(int *p) {
    func_02054344(p[3], func_020624d8, 0);
}
