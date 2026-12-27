int OS_IsThreadTerminated(void *p) {
    return *(int *)((char *)p + 0x64) == 2;
}
