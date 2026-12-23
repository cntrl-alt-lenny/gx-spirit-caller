/* func_02032e18: indirect-call dispatcher — invoke `p->f_eb8(arg)`. */

typedef int (*method_t)(int arg);

int func_02032e18(void *p, int arg) {
    method_t fn = *(method_t *)((char *)p + 0xeb8);
    return fn(arg);
}
