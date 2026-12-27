typedef struct node node_t;

typedef struct {
    char _pad0[0x428];
    void *set;
    int x42c;
    int x430;
} Owner;

extern void *func_020547cc(int size, int buckets, int (*hash)(int *key, int size),
                           int (*compare)(int *a, int *b), void (*release)(node_t *p));
extern void func_0205d92c(node_t *p);
extern int func_0205d9b8(int *key, int size);
extern int func_0205d9a8(int *a, int *b);

int func_0205d8d0(Owner **pp) {
    Owner *o = *pp;

    o->x430 = 0;
    o->x42c = 0;
    o->set = func_020547cc(0x1c, 4, func_0205d9b8, func_0205d9a8, func_0205d92c);
    return o->set != 0;
}
