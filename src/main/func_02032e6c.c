/* func_02032e6c: indirect-call dispatcher — invoke `p->f_ec0(arg)`. */

typedef int (*method_t)(void *arg);

int func_02032e6c(void *p, void *arg) {
    method_t fn = *(method_t *)((char *)p + 0xec0);
    return fn(arg);
}
