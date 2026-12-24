extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_020ffb10[];
extern char data_020ffb04[];

void *DArray_GetItem(char *s, int index) {
    if (index < 0 || index >= *(int *)s) {
        Assert_Fail(data_020ffb10, data_020ffb04, 0, 0x94);
    }
    if (index < 0 || index >= *(int *)s) {
        return 0;
    }
    return *(char **)(s + 0x14) + *(int *)(s + 0x8) * index;
}
