struct DArray;
typedef struct {
    char *data;
    int _4;
    int len;
} buf_0206133c_t;
typedef struct {
    char _0[0x50];
    buf_0206133c_t buf;
    int _5c;
    struct DArray *list;
} Obj;
extern void DArray_DeleteItem(struct DArray *array, int index);
extern void *DArray_GetItem(struct DArray *array, int index);
extern int DArray_GetCount(void *array);
extern void Gt2_RemoveBufferRange(buf_0206133c_t *b, int off, int n);
extern int Gt2_CompareSequences(int a, int b);

int Gt2_DropAcknowledgedMessages(Obj *self, int nextExpected) {
    int count;
    int i;
    int base;
    int *entry;

    count = DArray_GetCount(self->list);
    if (count == 0) return 1;
    for (i = 0; i < count; i++) {
        if (Gt2_CompareSequences(*(unsigned short *)((char *)DArray_GetItem(self->list, i) + 8), nextExpected) >= 0)
            break;
    }
    if (i == 0) return 1;
    while (i-- != 0) {
        DArray_DeleteItem(self->list, i);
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
    Gt2_RemoveBufferRange(&self->buf, 0, base);
    return 1;
}
