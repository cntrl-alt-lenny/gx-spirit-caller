extern void GsMem_Free(int);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100260[], data_02100280[], data_02100290[];
typedef struct { int x0; int count; void *items; void *xc; void *x10; } Data;
typedef struct { char pad[0x38]; int count; void **a; void **b; } Arrays;
typedef struct Node { void (*callback)(void *, void *, int); int arg; void *data; int kind; } Node;
void func_02058334(void *ctx, Node *n) {
    if (n->callback == 0) Assert_Fail(data_02100260, data_02100280, 0, 0x6e);
    if (n->data == 0) Assert_Fail(data_02100290, data_02100280, 0, 0x6f);
    n->callback(ctx, n->data, n->arg);
    if (n->kind == 2) {
        GsMem_Free((int)((Data *)n->data)->items);
        ((Data *)n->data)->items = 0;
    } else if (n->kind == 3) {
        Arrays *p = n->data;
        int i;
        for (i = 0; i < p->count; i++) {
            GsMem_Free((int)p->a[i]);
            p->a[i] = 0;
            GsMem_Free((int)p->b[i]);
            p->b[i] = 0;
        }
        GsMem_Free((int)p->a);
        p->a = 0;
        GsMem_Free((int)p->b);
        p->b = 0;
    } else if (n->kind == 4) {
        Data *p = n->data;
        GsMem_Free((int)p->xc);
        p->xc = 0;
    } else if (n->kind == 7) {
        Data *p = n->data;
        if (p->x10 != 0) { GsMem_Free((int)p->x10); p->x10 = 0; }
    } else if (n->kind == 8) {
        Data *p = n->data;
        if (p->items != 0) { GsMem_Free((int)p->items); p->items = 0; }
    } else if (n->kind == 9) {
        Data *p = n->data;
        int i;
        for (i = 0; i < p->count; i++) {
            GsMem_Free((int)((void **)p->items)[i]);
            ((void **)p->items)[i] = 0;
        }
        GsMem_Free((int)p->items);
        p->items = 0;
    }
    GsMem_Free((int)n->data);
    n->data = 0;
    GsMem_Free((int)n);
}
