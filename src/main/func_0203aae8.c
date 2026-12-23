/* func_0203aae8: count the object's timer down, then drop one reference from
 * every child listed in ids[] (0xffff ends the list), freeing those that reach
 * zero. The loop never exits at the bottom, so the compiler's epilogue after it
 * (0x0203ab98) is unreachable. */
typedef struct Node Node;
typedef struct { char pad10[0x10]; Node *node; char pad57[0x43]; unsigned char flags; } Context;
typedef struct Obj0203a8dc { char pad_8[8]; void *f8; char pad_14[8]; unsigned int f14; char pad1c[4]; unsigned char refs; } Obj0203a8dc;
typedef struct { int f0, active; char pad10[8]; Node *node; int ids[8]; Obj0203a8dc *objects[8]; unsigned short mask; char pad56[2]; unsigned char enabled; signed char timer; } State;
extern void *func_0203a84c(int a0);
extern void func_0203a8dc(Obj0203a8dc *obj);
extern void func_0203a950(Context *ctx);
void func_0203aae8(State *s) {
    int *id;
    Obj0203a8dc **slot;
    int i;
    Obj0203a8dc *obj;
    if (!s) return;
    s->timer--;
    if (s->timer <= 0) { s->active = 0; s->enabled = 0; }
    func_0203a950((Context *)s);
    i = -1;
    slot = s->objects;
    id = s->ids;
    for (;;) {
        if (*id == 0xffff) return;
        obj = *slot;
        ++i;
        if (!obj && !(s->mask & (1 << i))) obj = func_0203a84c(*id);
        if (obj && --obj->refs == 0) {
            func_0203a8dc(obj);
            *slot = 0;
        }
        ++id;
        ++slot;
    }
}
