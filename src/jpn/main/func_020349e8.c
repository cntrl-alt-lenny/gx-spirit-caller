/* func_020349e8: thunk — `Task_PostLocked` with r2 = 0. */

extern void *Task_PostLocked(int size, int alignment, int group);

void *func_020349e8(int a, int b, int _unused, int d) {
    return Task_PostLocked(a, b, 0);
}
