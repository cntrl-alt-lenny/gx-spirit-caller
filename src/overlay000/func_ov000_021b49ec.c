typedef struct {
    short x, y;
} Point;

typedef struct {
    Point pos;
    int data[2];
} Entry;

typedef struct {
    unsigned short *indices;
    int count;
    int capacity;
} Bucket;

typedef struct {
    char pad[0x38];
    Bucket *buckets;
    unsigned size:16;
    unsigned stride:16;
} Map;

extern unsigned long long func_020b3a7c(unsigned, unsigned);

static inline int equal(const Point *a, const Point *b) {
    if (a->x == b->x && a->y == b->y)
        return 1;
    return 0;
}

Entry *func_ov000_021b49ec(Map *map, Entry **table, Point p) {
    Entry *entries = *table;
    unsigned hash = func_020b3a7c(p.x + p.y * map->stride, map->size) >> 32;
    Bucket *bucket = &map->buckets[hash];
    unsigned short *indices = bucket->indices;
    int i;
    int count = bucket->count;

    for (i = 0; i < count; i++, indices++) {
        Entry *entry = &entries[*indices];
        Point key = p;
        if (equal(&entry->pos, &key))
            return entry;
    }
    return 0;
}
