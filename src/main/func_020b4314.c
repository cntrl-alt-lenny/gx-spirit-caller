/* func_020b4314: minimal pass-through thunk to sys_exit. */

extern void sys_exit(void *status);

void func_020b4314(void *p) {
    sys_exit(p);
}
