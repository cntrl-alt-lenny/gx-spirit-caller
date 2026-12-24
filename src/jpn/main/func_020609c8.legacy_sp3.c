#include <runtime/stdio.h>

extern char *func_02060c28(char *s, char *name);
extern int func_02060b10(int a0, int a1, int a2);
extern int *DArray_GetItem(void *a0, int a1);
extern void func_02060590(int a0, int a1, int a2, int a3, int a4);
extern char data_021012d8[];
extern char data_021012fc[];
extern void *data_0219e438;

void func_020609c8(void *a0, int unused1) {
    int v1 = atol(func_02060c28(a0, data_021012fc));
    int v2 = atol(func_02060c28(a0, data_021012d8));
    int retval = func_02060b10(3, v2, 0);

    if (retval == -1) {
        return;
    }

    int *obj = DArray_GetItem(data_0219e438, retval);
    obj[2] = v1;
    func_02060590(retval, v1 > 0, 0, 0, 0);
}
