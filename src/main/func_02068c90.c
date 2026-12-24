/* func_02068c90: thunk — `func_020685c8(*(int *)(p + 0x0))`. */

extern int func_020685c8(int v, unsigned int divisor);

int func_02068c90(int *p, unsigned int divisor) {
    return func_020685c8(*(int *)((char *)p + 0x0), divisor);
}
