extern void sys_writec(char *p);

int Runtime_WriteConsole(int handle, char *arr, unsigned int *countPtr, int arg) {
    unsigned int i;
    unsigned int count = *countPtr;
    for (i = 0; i < count; i++) {
        sys_writec(arr + i);
    }
    return 0;
}
