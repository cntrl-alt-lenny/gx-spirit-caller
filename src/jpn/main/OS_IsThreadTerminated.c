/* OS_IsThreadTerminated: returns `p->f_64 == 2`. */

int OS_IsThreadTerminated(void *p) {
    return *(int *)((char *)p + 0x64) == 2;
}
