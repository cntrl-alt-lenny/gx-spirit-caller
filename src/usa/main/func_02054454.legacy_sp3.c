extern char data_020ffaac[];
extern char data_020ffaa0[];
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern int func_02053c9c(int *p, int a1, int a2, int a3, int a5);
struct Self02053e58 { int count; };
extern void func_02053de4(struct Self02053e58 *self, int idx);

typedef struct {
    int **lists;
    int arg;
    int unused;
    int (*hash)(int, int);
    int compare;
} Set;

int func_02054454(Set *self, int value) {
    int bucket;
    int index;
    if (self == 0) {
        func_020a6c60(data_020ffaac, data_020ffaa0, 0, 0x82);
    }
    if (self == 0) return 0;
    bucket = self->hash(value, self->arg);
    index = func_02053c9c(self->lists[bucket], value, self->compare, 0, 0);
    if (index == -1) return 0;
    func_02053de4((struct Self02053e58 *)self->lists[bucket], index);
    return 1;
}
