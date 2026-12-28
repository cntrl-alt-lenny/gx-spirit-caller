/* Sort callback: orders two objects by the number stored under the current sort key. */
typedef struct Object Object;
typedef struct {
    char pad[0x498];
    int key;
    int ascending;
} SortState;

extern SortState *gGsServerListBeingSorted;
extern double GsServer_GetNumericField(Object *self, int key, double fallback);

int GsServerList_CompareNumericFields(Object **a, Object **b) {
    Object *right = *b;
    Object *left = *a;
    double l = GsServer_GetNumericField(left, gGsServerListBeingSorted->key, 0.0);
    double r = GsServer_GetNumericField(right, gGsServerListBeingSorted->key, 0.0);
    double diff = l - r;

    if (!gGsServerListBeingSorted->ascending) diff = 0.0 - diff;
    if ((float)diff > 0.0f) return 1;
    return (float)diff < 0.0f ? -1 : 0;
}
