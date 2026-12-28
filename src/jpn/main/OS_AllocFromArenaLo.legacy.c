extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void OS_SetArenaLo(unsigned int idx, unsigned int v);

void *OS_AllocFromArenaLo(unsigned int idx, unsigned int size, unsigned int alignment) {
    unsigned int start;
    unsigned int end;
    unsigned int mask;

    start = OS_GetArenaLo(idx);
    if (start == 0) {
        return 0;
    }
    mask = ~(alignment - 1);
    start = (start + alignment - 1) & mask;
    end = start + size;
    end += alignment;
    end = mask & (end - 1);
    if (end > OS_GetArenaHi(idx)) {
        return 0;
    }
    OS_SetArenaLo(idx, end);
    return (void *)start;
}
