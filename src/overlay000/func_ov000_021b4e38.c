typedef struct { int x, y; } vec_t;
typedef struct { short x, y; } point_t;

typedef struct {
    point_t pos;
    signed cost : 20;
    unsigned open : 1;
    unsigned closed : 1;
    unsigned reserved : 10;
    signed distance : 20;
    signed parent : 12;
} Entry;

typedef struct {
    Entry *data;
    int count, capacity;
} Entries;

struct Stack {
    int *data;
    int count, capacity;
};

struct Context {
    Entries entries;
    struct Stack indices;
    char pad18[0xc];
    vec_t goal;
    unsigned ready : 1;
    unsigned rest : 31;
};

typedef struct {
    unsigned short *data;
    int count, capacity;
} Bucket;

typedef struct {
    vec_t start;
    struct Context search;
    Bucket *buckets;
    unsigned bucketCount : 16;
    unsigned width : 16;
    unsigned flags;
} Context;

typedef struct { point_t pos; int a, b; } node_t;
typedef struct { node_t *data; int count, capacity; } list_t;

/* This caller supplies the goal and uses the returned context pointer. */
extern struct Context *func_ov011_021d2278(void *p, vec_t goal);
extern void func_ov000_021b4cdc(struct Context *ctx);
/* Fill32 consumes the fill word, destination and byte count in r0-r2. */
extern void Fill32(unsigned value, void *dest, int size);
extern void func_ov011_021d2290(point_t *out, vec_t in);
extern Entry *func_ov000_021b4ac4(Context *ctx, Entries *entries, point_t pos);
extern int func_ov011_021d2330(point_t a, point_t b);
extern void func_ov000_021b44dc(struct Context *ctx, struct Stack *stack, Entry *entry);
extern void func_020931f8(void);
extern int func_ov000_021b49d8(const int *data);
extern int func_ov000_021b44b4(void *context, struct Stack *stack);
extern int func_ov000_021b4db4(void *context, const point_t *point, vec_t in);
extern void func_ov000_021b53a0(struct Context *ctx, Entry *entry);
extern void func_ov000_021b5358(struct Context *ctx);
extern int func_ov011_021d2428(void *unused, point_t *p, list_t *list);
extern Entry *func_ov000_021b4e1c(struct Context *ctx, int index);
extern int func_ov011_021d2390(point_t *a, point_t *b, vec_t c);
extern void func_ov000_021b4758(struct Context *ctx, struct Stack *stack, Entry *entry);
extern void Task_InvokeLocked(void *p);
extern int func_ov011_021d2c5c(void);

static inline void release(list_t *list) {
    if (list->data) {
        Task_InvokeLocked(list->data);
        list->data = 0;
    }
}

static inline node_t *pop(list_t *list) {
    if (list->count == 0) return 0;
    return &list->data[--list->count];
}

static inline int different(struct Context *ctx, int index, point_t pos) {
    Entry *parent = func_ov000_021b4e1c(ctx, index);
    if (parent->pos.x != pos.x || parent->pos.y != pos.y) return 1;
    return 0;
}

int func_ov000_021b4e38(struct Context *ctx, Context *map) {
    struct Context *search = func_ov011_021d2278(map, map->search.goal);
    list_t neighbours;
    Entry candidate;
    if (!search) return 1;
    if (!search->ready) {
        Bucket *bucket;
        unsigned i;
        point_t start, goal;
        Entry *entry;
        func_ov000_021b4cdc(search);
        for (i = 0; i < map->bucketCount; i++) {
            bucket = &map->buckets[i];
            if (bucket->data) {
                Fill32(0, bucket->data, bucket->capacity * 2);
                bucket->count = 0;
            }
        }
        func_ov011_021d2290(&start, map->start);
        entry = func_ov000_021b4ac4(map, &map->search.entries, start);
        entry->open = 1;
        entry->closed = 0;
        entry->parent = -1;
        entry->cost = 0;
        func_ov011_021d2290(&goal, search->goal);
        entry->distance = func_ov011_021d2330(entry->pos, goal);
        func_ov000_021b44dc(ctx, &search->indices, entry);
    }

    func_020931f8();
    while (!func_ov000_021b49d8((const int *)&search->indices)) {
        int index = func_ov000_021b44b4(ctx, &search->indices);
        if (func_ov000_021b4db4(search, &ctx->entries.data[index].pos, map->search.goal)) {
            func_ov000_021b53a0(ctx, &ctx->entries.data[index]);
            map->flags |= 0x100;
            func_ov000_021b5358(ctx);
            return 1;
        }
        neighbours.data = 0;
        func_ov011_021d2428(map, &ctx->entries.data[index].pos, &neighbours);
        while (neighbours.count) {
            point_t pos = pop(&neighbours)->pos;
            Entry *current, *entry;
            candidate.pos.x = pos.x;
            candidate.pos.y = pos.y;
            if (ctx->entries.data[index].parent != -1 && !different(ctx, index, candidate.pos))
                continue;
            candidate.parent = index;
            current = &ctx->entries.data[index];
            candidate.cost = func_ov011_021d2390(&candidate.pos, &current->pos, ctx->goal) + current->cost;
            candidate.distance = candidate.cost;
            entry = func_ov000_021b4ac4(map, &map->search.entries, candidate.pos);
            if (entry->open && candidate.distance > entry->distance) continue;
            if (entry->closed && candidate.distance > entry->distance) continue;
            entry->closed = 0;
            entry->parent = candidate.parent;
            entry->cost = candidate.cost;
            entry->distance = candidate.distance;
            if (entry->open) {
                func_ov000_021b4758(ctx, &search->indices, entry);
            } else {
                entry->open = 1;
                func_ov000_021b44dc(ctx, &search->indices, entry);
            }
        }
        ctx->entries.data[index].closed = 1;
        release(&neighbours);
        if (func_ov011_021d2c5c()) {
            release(&neighbours);
            return 0;
        }
        release(&neighbours);
    }
    return 0;
}
