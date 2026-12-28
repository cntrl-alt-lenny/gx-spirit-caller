/* Link_AllocMemory: thunk — `Task_PostLocked` with r2 = 0. */

extern void *Task_PostLocked(int size, int alignment, int group);

void *Link_AllocMemory(int size, int alignment) {
    return Task_PostLocked(size, alignment, 0);
}
