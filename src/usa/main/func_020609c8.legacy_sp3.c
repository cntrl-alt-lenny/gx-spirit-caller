#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a0, int a1, int a2);
extern int *DArray_GetItem(void *array, int index);
extern void GsData_CompleteRequest(int index, int a1, int a2, int a3, int a4);
extern char data_021012d8[];
extern char data_021012fc[];
extern void *data_0219e438;

void func_020609c8(void *a0, int unused1) {
    int v1 = atol(GsData_GetReplyField(a0, data_021012fc));
    int v2 = atol(GsData_GetReplyField(a0, data_021012d8));
    int retval = GsData_FindRequest(3, v2, 0);

    if (retval == -1) {
        return;
    }

    int *obj = DArray_GetItem(data_0219e438, retval);
    obj[2] = v1;
    GsData_CompleteRequest(retval, v1 > 0, 0, 0, 0);
}
