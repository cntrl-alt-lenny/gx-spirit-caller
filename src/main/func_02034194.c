/* func_02034194: thunk — `Task_PostLocked` with r2 = 3. */

extern void *Task_PostLocked(int size, int alignment, int group);

void *func_02034194(int a, int b, int _unused, int d) {
    return Task_PostLocked(a, b, 3);
}
