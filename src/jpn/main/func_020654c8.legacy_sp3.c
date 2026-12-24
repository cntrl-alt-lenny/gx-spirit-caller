extern void *data_0219e888;
extern int DArray_GetCount(void *p);
extern void *DArray_GetItem(char *s, int index);
extern void func_0206551c(void *p);

void func_020654c8(void) {
    int i;

    if (data_0219e888 == 0) {
        return;
    }
    for (i = DArray_GetCount(data_0219e888) - 1; i >= 0; i--) {
        func_0206551c(DArray_GetItem(data_0219e888, i));
    }
}
