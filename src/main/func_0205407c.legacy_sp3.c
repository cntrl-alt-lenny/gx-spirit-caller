extern char data_020ffb04;
extern char data_020ffb5c;
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_02053fc4(void *arr, void *val, int idx);

typedef struct { int count; } Self0205407c;

void func_0205407c(Self0205407c *self, void *val) {
    if (self == 0) {
        Assert_Fail(&data_020ffb5c, &data_020ffb04, 0, 0xa0);
    }
    if (self == 0) return;
    func_02053fc4(self, val, self->count);
}
