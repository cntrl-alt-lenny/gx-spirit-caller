extern int Sound_InitArchiveAndHeap(int name, int base, int size, int priority, int arg);

int Sound_Init(int name, int base, int size, int priority, int arg) {
    return Sound_InitArchiveAndHeap(name, base, size, priority, arg);
}
