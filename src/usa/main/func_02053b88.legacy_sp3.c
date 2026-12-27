/* Delete entries from the end of the array towards the start. */

extern int  DArray_GetCount(void *array);
extern void DArray_DeleteItem(void *self, int idx);

void func_02053b88(void *self) {
    int i = DArray_GetCount(self) - 1;
    while (i >= 0) {
        DArray_DeleteItem(self, i);
        i--;
    }
}
