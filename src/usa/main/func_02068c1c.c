/* func_02068c1c: thunk — `func_02068554(*(int *)(p + 0x0))`. */

extern int func_02068554(int v, unsigned int divisor);

int func_02068c1c(int *p, unsigned int divisor) {
    return func_02068554(*(int *)((char *)p + 0x0), divisor);
}
