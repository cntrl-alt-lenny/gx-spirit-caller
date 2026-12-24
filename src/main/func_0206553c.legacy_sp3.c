extern void *data_0219e968;
extern int DArray_GetCount(void *p);
extern void *DArray_GetItem(char *s, int index);
extern void func_02065590(void *p);

void func_0206553c(void) {
    int i;

    if (data_0219e968 == 0) {
        return;
    }
    for (i = DArray_GetCount(data_0219e968) - 1; i >= 0; i--) {
        func_02065590(DArray_GetItem(data_0219e968, i));
    }
}
