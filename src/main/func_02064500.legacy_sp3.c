/* func_02064500: for each index from (DArray_GetCount(obj->f_10) - 1) down
 * to 0, look up a pointer via DArray_GetItem(obj->f_10, i) and pass its
 * dereferenced value to func_02064790.
 */
extern int DArray_GetCount(void *a0);
extern int *DArray_GetItem(void *a0, int a1);
extern void func_02064790(int a0);

typedef struct {
    unsigned char pad[0x10];
    void *f_10;
} func_02064500_Obj;

void func_02064500(func_02064500_Obj *obj) {
    int count = DArray_GetCount(obj->f_10);
    int i;

    for (i = count - 1; i >= 0; i--) {
        int *p = DArray_GetItem(obj->f_10, i);
        func_02064790(*p);
    }
}
