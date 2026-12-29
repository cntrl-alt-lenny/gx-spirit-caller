/* Link_AllocMemory: thunk — `Memory_AllocForGroup` with r2 = 0. */

extern void *Memory_AllocForGroup(int size, int alignment, int group);

void *Link_AllocMemory(int size, int alignment) {
    return Memory_AllocForGroup(size, alignment, 0);
}
