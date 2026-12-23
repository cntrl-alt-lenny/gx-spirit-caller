/* Sort callback: orders two objects by the number stored under the current sort key. */
typedef struct Object Object;
typedef struct {
    char pad[0x498];
    int key;
    int ascending;
} SortState;

extern SortState *data_0219ecd4;
extern double func_020689e4(Object *self, int key, double fallback);

int func_0206b96c(Object **a, Object **b) {
    Object *right = *b;
    Object *left = *a;
    double l = func_020689e4(left, data_0219ecd4->key, 0.0);
    double r = func_020689e4(right, data_0219ecd4->key, 0.0);
    double diff = l - r;

    if (!data_0219ecd4->ascending) diff = 0.0 - diff;
    if ((float)diff > 0.0f) return 1;
    return (float)diff < 0.0f ? -1 : 0;
}
