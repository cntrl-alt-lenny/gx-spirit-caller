/* func_02061fa4: one-shot state-transition guard. If self->field_c != 7,
 * set it to 7 and fire two teardown-ish calls, each taking the address
 * of the (stack-homed) self parameter. */

typedef struct Sub02061fa4 {
    char _pad_c[0xc];
    void *fc;    /* +0xc */
    void *f10;   /* +0x10 */
} Sub02061fa4;

typedef struct Obj02061fa4 {
    char _pad_08[0x8];
    Sub02061fa4 *f8;    /* +0x8 */
    int field_c;          /* +0xc */
} Obj02061fa4;

extern int GsHash_DeleteItem(void *self, void *value);
extern void DArray_AppendItem(void *self, void *val);

void func_02061fa4(Obj02061fa4 *self) {
    if (self->field_c == 7) return;

    self->field_c = 7;
    GsHash_DeleteItem(self->f8->fc, &self);
    DArray_AppendItem(self->f8->f10, &self);
}
