#include <runtime/stdio.h>

extern char *func_02060c9c(char *s, char *name);
extern int func_02060b84(int a0, int a1, int a2);
extern int *DArray_GetItem(void *a0, int a1);
extern void func_02060604(int a0, int a1, int a2, int a3, int a4);
extern char data_021013b8[];
extern char data_021013dc[];
extern void *data_0219e518;

void func_02060a3c(void *a0, int unused1) {
    int v1 = atol(func_02060c9c(a0, data_021013dc));
    int v2 = atol(func_02060c9c(a0, data_021013b8));
    int retval = func_02060b84(3, v2, 0);

    if (retval == -1) {
        return;
    }

    int *obj = DArray_GetItem(data_0219e518, retval);
    obj[2] = v1;
    func_02060604(retval, v1 > 0, 0, 0, 0);
}
