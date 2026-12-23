typedef struct {
    int pad0;
    char *base;
    int start;
    int len;
} Region;

extern void func_020927e4(void *ptr, int size);
extern void func_02092858(void *ptr, int size);
extern void func_02094500(void *dst, int val, int size);

void func_02098ba4(Region *r) {
    char *base = r->base;
    int start = r->start;
    int end = start + r->len;
    func_02092858(base, end);
    func_020927e4(base, end);
    func_02094500(base + start, 0, end - start);
}
