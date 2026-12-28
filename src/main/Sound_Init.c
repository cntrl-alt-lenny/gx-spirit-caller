extern int Sound_InitArchiveAndHeap(char *path, char *memory, int size, int priority,
        int loadPriority);

int Sound_Init(char *name, char *base, int size, int priority, int arg) {
    return Sound_InitArchiveAndHeap(name, base, size, priority, arg);
}
