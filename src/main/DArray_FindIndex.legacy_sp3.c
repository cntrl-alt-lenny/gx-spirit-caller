extern void *DArray_GetItem(int *array, int index);
extern void *DArray_FindInsertionPoint(void *key, char *base, int diff, int size,
                           int (*cmp)(void *, void *), int *found);
extern void *func_02053ba4(void *key, char *base, int diff, int size, int (*cmp)(void *, void *));

int DArray_FindIndex(int *p, void *a1, int (*a2)(void *, void *), int a3, int a5) {
    int flag = 1;
    int deref;
    char *result;

    if (p == 0) {
        goto fail;
    }
    deref = *p;
    if (deref != 0) {
        goto body;
    }
fail:
    return -1;
body:
    if (a5 != 0) {
        char *v = DArray_GetItem(p, a3);
        result = DArray_FindInsertionPoint(a1, v, deref - a3, p[2], a2, &flag);
    } else {
        char *v = DArray_GetItem(p, a3);
        result = func_02053ba4(a1, v, deref - a3, p[2], a2);
    }
    if (result == 0) {
        goto fail2;
    }
    if (flag == 0) {
        goto fail2;
    }
    return (result - *(char **)(p + 5)) / p[2];
fail2:
    return -1;
}
