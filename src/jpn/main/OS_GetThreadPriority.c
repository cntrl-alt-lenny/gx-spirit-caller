int OS_GetThreadPriority(void *p) {
    return *(int *)((char *)p + 0x70);
}
