extern void *data_0219e518;
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(char *array, int index);

int GsData_FindRequest(int a, int b, int c) {
    int *e;
    int i;

    if (data_0219e518 == 0) {
        return -1;
    }
    for (i = 0; i < DArray_GetCount(data_0219e518); i++) {
        e = DArray_GetItem(data_0219e518, i);
        if (e[0] == a && e[1] == b && e[2] == c) {
            return i;
        }
    }
    return -1;
}
