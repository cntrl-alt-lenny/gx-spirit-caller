void OS_SetThreadDestructor(void *p, int value) {
    *(int *)((char *)p + 0xb4) = value;
}
