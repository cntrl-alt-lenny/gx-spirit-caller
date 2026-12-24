/* func_0206254c: tail-call func_0206255c with `*p` (deref 1st arg). */
extern void func_0206255c(int a);
void func_0206254c(int *p) {
    func_0206255c(*p);
}
