typedef struct node_02031f9c {
    struct node_02031f9c *next;
    char pad4[8];
    unsigned short a, b;
    unsigned int flags;
    unsigned int pos, limit;
    unsigned char *data;
} node_02031f9c_t;
typedef struct {
    char pad[12];
    node_02031f9c_t *first;
} list_02031f9c_t;
typedef struct {
    unsigned short id, pos, size;
    unsigned char flags, pad;
} Packet;
extern void func_02031f9c(list_02031f9c_t *l);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern void func_020945f4(void *dst, int value, unsigned int size);
unsigned int func_020321b0(list_02031f9c_t *l, unsigned char *dst, unsigned int capacity) {
    unsigned int used;
    int aligned;
    node_02031f9c_t *n;
    if (l == 0) return 0;
    used = 0;
    func_02031f9c(l);
    for (n = l->first; n != 0; n = n->next) {
        if (n->pos < n->limit) {
            int remaining;
            int size;
            if (used >= capacity) break;
            size = capacity - used - 8;
            if (size <= 0) break;
            remaining = n->limit - n->pos;
            if (remaining < size) size = remaining;
            aligned = (size + 3) & ~3;
            if (aligned > 0) {
                Packet *p = (Packet *)(dst + used);
                p->id = n->a | (n->b << 11);
                p->pos = n->pos;
                used += 8;
                p->size = size;
                p->flags = 0;
                if (n->pos == 0) p->flags |= 1;
                if (n->pos + size >= n->limit) p->flags |= 2;
                func_02094688(n->data + n->pos, dst + used, size);
                used += size;
                if (size < aligned) {
                    int padding = aligned - size;
                    func_020945f4(dst + used, 0, padding);
                    used += padding;
                }
            }
            n->pos += size;
            if (n->pos < n->limit) break;
        }
    }
    return used;
}
