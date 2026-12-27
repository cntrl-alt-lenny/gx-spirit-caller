extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_020ffa30[];
extern char data_020ffa24[];

void *DArray_GetItem(char *array, int index) {
    if (index < 0 || index >= *(int *)array) {
        Assert_Fail(data_020ffa30, data_020ffa24, 0, 0x94);
    }
    if (index < 0 || index >= *(int *)array) {
        return 0;
    }
    return *(char **)(array + 0x14) + *(int *)(array + 0x8) * index;
}
