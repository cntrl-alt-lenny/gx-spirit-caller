struct Self02053e58 { int count; };
typedef struct {
    char *data;
    int _4;
    int len;
} buf_0206133c_t;
typedef struct {
    char _0[0x50];
    buf_0206133c_t buf;
    int _5c;
    char *list;
} Obj;
extern void DArray_DeleteItem(struct Self02053e58 *self, int idx);
extern void *DArray_GetItem(char *array, int index);
extern int DArray_GetCount(void *array);
extern void func_020612c8(buf_0206133c_t *b, int off, int n);
extern int func_0206440c(int a, int b);

int func_02064228(Obj *self, int value) {
    int count;
    int i;
    int base;
    int *entry;

    count = DArray_GetCount(self->list);
    if (count == 0) return 1;
    for (i = 0; i < count; i++) {
        if (func_0206440c(*(unsigned short *)((char *)DArray_GetItem(self->list, i) + 8), value) >= 0)
            break;
    }
    if (i == 0) return 1;
    while (i-- != 0) {
        DArray_DeleteItem((struct Self02053e58 *)self->list, i);
    }
    count = DArray_GetCount(self->list);
    if (count == 0) {
        self->buf.len = 0;
        return 1;
    }
    base = *(int *)DArray_GetItem(self->list, 0);
    for (i = 0; i < count; i++) {
        entry = DArray_GetItem(self->list, i);
        *entry -= base;
    }
    func_020612c8(&self->buf, 0, base);
    return 1;
}
