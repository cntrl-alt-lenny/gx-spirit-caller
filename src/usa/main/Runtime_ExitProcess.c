/* Runtime_ExitProcess: minimal pass-through thunk to sys_exit. */

extern void sys_exit(void *status);

void Runtime_ExitProcess(void *p) {
    sys_exit(p);
}
