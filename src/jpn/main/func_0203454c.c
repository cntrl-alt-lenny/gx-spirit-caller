/* func_0203454c: thunk — `Task_PostLocked` with r2 = 3. */

extern void *Task_PostLocked(int size, int alignment, int group);

void *func_0203454c(int a, int b) {
    return Task_PostLocked(a, b, 3);
}
