/* func_020b4220: minimal pass-through thunk to sys_exit. */

extern void sys_exit(void *status);

void func_020b4220(void *p) {
    sys_exit(p);
}
