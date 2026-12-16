typedef struct { short x, y; } point_t;

typedef struct {
    unsigned cost : 20;
    unsigned open : 1;
    unsigned closed : 1;
    unsigned reserved : 10;
    unsigned distance : 20;
    signed parent : 12;
} State;

typedef struct {
    point_t pos;
    State state;
} Entry;

typedef struct {
    Entry *data;
    int count;
    int capacity;
} Entries;

typedef struct {
    unsigned short *data;
    int count;
    int capacity;
} Bucket;

typedef struct {
    char pad[0x38];
    Bucket *buckets;
    unsigned bucketCount : 16;
    unsigned width : 16;
} Context;

extern Entry *func_ov000_021b49ec(Context *ctx, Entries *entries, point_t pos);
extern void Task_InvokeLocked(void *p);
/* This caller passes a byte size and uses the returned buffer. */
extern void *Task_PostLocked(int size, int align, int flags);
extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern void Copy32(const void *src, void *dest, int size_bytes);
/* Unsigned division returns the remainder in the upper word. */
extern unsigned long long func_020b3a7c(unsigned value, unsigned divisor);

static inline void setPoint(point_t *dest, point_t pos) {
    dest->x = pos.x;
    dest->y = pos.y;
}

Entry *func_ov000_021b4ac4(Context *ctx, Entries *entries, point_t pos) {
    Entry *found = func_ov000_021b49ec(ctx, entries, pos);
    Entry entry;
    Entry *dest;
    unsigned short index;
    Bucket *bucket;

    if (found != 0) {
        return found;
    }

    setPoint(&entry.pos, pos);
    entry.state.open = 0;
    entry.state.closed = 0;
    entry.state.parent = -1;

    if (entries->count >= entries->capacity) {
        Entry *old = entries->data;
        int capacity = entries->capacity * 2;
        entries->data = Task_PostLocked(capacity * sizeof(Entry), 4, 0);
        Fill32(0, entries->data, capacity * sizeof(Entry));
        Copy32(old, entries->data, entries->capacity * sizeof(Entry));
        Task_InvokeLocked(old);
        entries->capacity = capacity;
    }
    dest = &entries->data[entries->count];
    setPoint(&dest->pos, entry.pos);
    dest->state = entry.state;
    entries->count++;

    index = entries->count - 1;
    bucket = &ctx->buckets[func_020b3a7c(entry.pos.y * ctx->width + entry.pos.x,
                                       ctx->bucketCount) >> 32];
    if (bucket->count >= bucket->capacity) {
        int capacity = bucket->capacity * 2;
        unsigned short *old = bucket->data;
        bucket->data = Task_PostLocked(capacity * sizeof(unsigned short), 4, 0);
        Fill32(0, bucket->data, capacity * sizeof(unsigned short));
        Copy32(old, bucket->data, bucket->capacity * sizeof(unsigned short));
        Task_InvokeLocked(old);
        bucket->capacity = capacity;
    }
    bucket->data[bucket->count] = index;
    bucket->count++;
    return entries->data + entries->count - 1;
}
