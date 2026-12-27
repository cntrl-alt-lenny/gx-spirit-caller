/* func_0206448c: for each index from (DArray_GetCount(obj->f_10) - 1) down
 * to 0, look up a pointer via DArray_GetItem(obj->f_10, i) and pass its
 * dereferenced value to func_0206471c.
 */
extern int DArray_GetCount(void *array);
extern int *DArray_GetItem(void *array, int index);
extern void func_0206471c(int self);

typedef struct {
    unsigned char pad[0x10];
    void *f_10;
} func_02064500_Obj;

void func_0206448c(func_02064500_Obj *obj) {
    int count = DArray_GetCount(obj->f_10);
    int i;

    for (i = count - 1; i >= 0; i--) {
        int *p = DArray_GetItem(obj->f_10, i);
        func_0206471c(*p);
    }
}
