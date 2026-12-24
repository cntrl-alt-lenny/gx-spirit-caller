/* func_0205ff4c: tail-call into func_0206043c(*p, b, 0x100). */

extern void func_0206043c(char *dst, char *src, int n);

void func_0205ff4c(void *p, char *msg) {
    func_0206043c(*(char **)p, msg, 0x100);
}
