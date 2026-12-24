/* func_02068c54: thunk — `func_0206b5d0(p + 0x4c)`. */

extern int func_0206b5d0(void *p, int);

int func_02068c54(void *p, int arg1) {
    return func_0206b5d0((char *)p + 0x4c, arg1);
}
