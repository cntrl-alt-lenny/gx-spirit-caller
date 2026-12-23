/* func_0205ff4c: tail-call into func_0206043c(*p, b, 0x100). */

extern int func_0206043c(char *dst, char *src, int n);

int func_0205ff4c(void *p, char *msg) {
    return func_0206043c(*(char **)p, msg, 0x100);
}
