typedef unsigned int u32;
typedef struct { signed char type; char pad[7]; u32 start, size, start2, size2; } Query;
typedef struct { char pad[0x60]; unsigned int a:1, dirty:1, b:23, count:5, c:2; } Arg;
typedef struct Entry { void *item; int kind; Arg *arg; union { struct { unsigned int skip:1, offset:22, pad:6, end:1, special:1, last:1; } bits; u32 flags; } state; u32 start, size; } Entry;
typedef struct { char pad[0x1940]; Entry entries[256]; unsigned short unk; unsigned short index, count; } Globals;
extern Globals data_0218cbc8;
/* Fill32 is assembly with a void definition; its actual ABI takes value, destination, size. */
extern void Fill32(int value, void *dst, int size);
int func_02010408(void *item, Arg *arg, int kind, int flag) {
    Entry *entry = &data_0218cbc8.entries[data_0218cbc8.index];
    Query *q = 0;
    Globals *g = &data_0218cbc8;
    u32 size;
    Fill32(0, entry, 0x18);
    if (data_0218cbc8.count >= 256) return 0;
    entry->item = item;
    entry->kind = kind;
    entry->arg = arg;
    entry->state.bits.skip = flag;
    entry->state.bits.last = 1;
    if (entry->state.bits.skip == 0) { arg->dirty = 1; arg->count++; }
    switch (entry->kind) {
    case 0:
        q = entry->item;
        entry->start = q->start;
        entry->size = q->size;
        entry->state.bits.end = 1;
        if (q->type == 5) entry->state.bits.end = 0;
        break;
    case 1:
        { u32 *p = entry->item; entry->start = p[0]; entry->size = p[1]; entry->state.bits.end = 1; }
        break;
    default: return 0;
    }
    g->index++;
    g->count++;
    if (g->index >= 256) g->index = 0;
    size = entry->size;
    if (size > 0x4000) {
        u32 start = entry->start;
        int remain = size - 0x4000;
        u32 offset = 0x4000;
        entry->state.bits.last = 0;
        entry->size = 0x4000;
        entry->state.bits.offset = 0;
        entry->state.bits.end = 0;
        while (remain != 0) {
            Entry *next = &g->entries[g->index];
            Fill32(0, next, 0x18);
            *next = *entry;
            next->size = remain;
            next->state.bits.offset = offset; next->state.bits.end = 1;
            next->start = start + offset;
            if (entry->kind == 0 && q->type == 5) next->state.bits.end = 0;
            if (next->size > 0x4000) {
                next->size = 0x4000;
                next->state.bits.end = 0;
            }
            remain -= 0x4000;
            offset += 0x4000;
            if (remain <= 0) {
                remain = 0;
                next->state.bits.last = 1;
                if (entry->kind == 0 && q->type == 5) next->state.bits.last = 0;
            }
            if (entry->state.bits.skip == 0) { arg->dirty = 1; arg->count++; }
            g->count++;
            g->index++;
            if (g->index >= 256) g->index = 0;
        }
    }
    if (entry->kind == 0 && q->type == 5) {
        Entry *next = &g->entries[g->index];
        Fill32(0, next, 0x18);
        *next = *entry;
        next->state.bits.special = 1;
        entry->state.bits.last = 0;
        next->start = q->start2;
        next->size = q->size2;
        next->state.bits.end = 1;
        next->state.bits.last = 1;
        if (next->state.bits.skip == 0) { arg->dirty = 1; arg->count++; }
        g->index++;
        g->count++;
        if (g->index >= 256) g->index = 0;
    }
    return 1;
}
