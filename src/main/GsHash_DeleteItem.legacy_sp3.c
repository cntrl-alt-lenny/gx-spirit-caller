extern char data_020ffb8c[];
extern char data_020ffb80[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int DArray_FindIndex(int *p, void *a1, int (*a2)(void *, void *), int a3, int a5);
struct Self02053e58 { int count; };
extern void DArray_DeleteItem(struct Self02053e58 *self, int idx);

typedef struct {
    int **lists;
    int arg;
    int unused;
    int (*hash)(void *, int);
    int (*compare)(void *, void *);
} Set;

int GsHash_DeleteItem(Set *self, void *value) {
    int bucket;
    int index;
    if (self == 0) {
        Assert_Fail(data_020ffb8c, data_020ffb80, 0, 0x82);
    }
    if (self == 0) return 0;
    bucket = self->hash(value, self->arg);
    index = DArray_FindIndex(self->lists[bucket], value, self->compare, 0, 0);
    if (index == -1) return 0;
    DArray_DeleteItem((struct Self02053e58 *)self->lists[bucket], index);
    return 1;
}
