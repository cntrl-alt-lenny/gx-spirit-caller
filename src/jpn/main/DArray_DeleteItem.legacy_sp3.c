extern char data_020ffa24;
extern char data_020ffa30;
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_020542a0(void *self, int idx);
extern void DArray_RemoveSlot(void *self, int idx);

struct Self02053e58 { int count; };

void DArray_DeleteItem(struct Self02053e58 *self, int idx) {
    if (idx < 0 || idx >= self->count)
        Assert_Fail(&data_020ffa30, &data_020ffa24, 0, 0xca);

    func_020542a0(self, idx);
    DArray_RemoveSlot(self, idx);
}
