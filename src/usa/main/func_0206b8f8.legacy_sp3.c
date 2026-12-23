/* Sort callback: orders two objects by the number stored under the current sort key. */
typedef struct Object Object;
typedef struct {
    char pad[0x498];
    int key;
    int ascending;
} SortState;

extern SortState *data_0219ebf4;
extern double func_02068970(Object *self, int key, double fallback);

int func_0206b8f8(Object **a, Object **b) {
    Object *right = *b;
    Object *left = *a;
    double l = func_02068970(left, data_0219ebf4->key, 0.0);
    double r = func_02068970(right, data_0219ebf4->key, 0.0);
    double diff = l - r;

    if (!data_0219ebf4->ascending) diff = 0.0 - diff;
    if ((float)diff > 0.0f) return 1;
    return (float)diff < 0.0f ? -1 : 0;
}
