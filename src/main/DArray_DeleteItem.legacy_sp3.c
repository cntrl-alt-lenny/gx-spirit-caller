extern char data_020ffb04;
extern char data_020ffb10;
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_02054314(void *self, int idx);
extern void DArray_RemoveSlot(void *self, int idx);

struct Self02053e58 { int count; };

void DArray_DeleteItem(struct Self02053e58 *self, int idx) {
    if (idx < 0 || idx >= self->count)
        Assert_Fail(&data_020ffb10, &data_020ffb04, 0, 0xca);

    func_02054314(self, idx);
    DArray_RemoveSlot(self, idx);
}
