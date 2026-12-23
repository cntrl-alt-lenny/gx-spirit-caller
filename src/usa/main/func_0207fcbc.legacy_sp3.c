typedef struct { int field0; int field4; int field8; char pad[6]; unsigned short field12; } T_0207f8d8;
typedef struct { int field0; char pad[12]; unsigned short field10; unsigned short field12; } T_0207f8f8;
typedef struct { int field0; char pad1[8]; unsigned short field0xc; unsigned short field0xe; char pad2[2]; unsigned short field12; } T_0207f914;
extern int NNS_G2dGetCellDataByIdx(int *o, unsigned a1);
extern void *func_0207e9f0(void *p);
extern int func_0207f7e0(int *p, int x);
extern void func_0207f7f0(T_0207f8d8 *p, int a1, int a2);
extern void func_0207f810(T_0207f8f8 *p, unsigned short value);
/* No parameter list: the caller sign-extends the coordinates, while the callee's
 * definition takes them as unsigned short. */
extern void func_0207f82c();
extern void func_0207fdc0(int a0, int a1, int a2);
typedef struct { unsigned short id, value; union { struct { int x, y; short a, b; } full; struct { short x, y; } small; } u; } Item;
typedef struct { int a, b; } Pair;
typedef struct { int x; Pair *pairs; } Extra;
typedef struct { int a, b, c; Extra *extra; } Resource;
typedef struct { void *items; unsigned short count; } Header;
typedef struct { int a; unsigned flags; } Config;
typedef struct { Header *header; int pad[5]; Config *config; int pad2[4]; int result; Resource *resource; int handle; int state[5]; } Context;
static inline int has_handle(const Context *p) { return p->handle != -1 ? 1 : 0; }
void func_0207fcbc(Context *p)
{
    Item *item;
    Resource *resource;
    unsigned mode;
    if (p->header->count == 0) return;
    item = func_0207e9f0(p);
    resource = p->resource;
    p->result = NNS_G2dGetCellDataByIdx((int *)resource, item->id);
    mode = p->config->flags & 0xff;
    func_0207f7e0(p->state, 1);
    if (mode != 0) {
        if (mode == 2) {
            func_0207f82c((T_0207f914 *)p->state, item->u.small.x, item->u.small.y);
        } else {
            func_0207f7f0((T_0207f8d8 *)p->state, item->u.full.x, item->u.full.y);
            func_0207f810((T_0207f8f8 *)p->state, item->value);
            func_0207f82c((T_0207f914 *)p->state, item->u.full.a, item->u.full.b);
        }
    }
    switch (resource->extra != 0) { case 0: return; }
    switch (has_handle(p)) { case 0: return; }
    {
        Pair *pair = &resource->extra->pairs[item->id];
        func_0207fdc0(p->handle, pair->a, pair->b);
    }
}
