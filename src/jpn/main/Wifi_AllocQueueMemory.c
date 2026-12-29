/* Wifi_AllocQueueMemory: thunk — `Memory_AllocForGroup` with r2 = 3. */

extern void *Memory_AllocForGroup(int size, int alignment, int group);

void *Wifi_AllocQueueMemory(int a, int b) {
    return Memory_AllocForGroup(a, b, 3);
}
