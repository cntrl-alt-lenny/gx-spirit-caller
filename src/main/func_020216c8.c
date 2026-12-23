typedef struct { unsigned int flag0:1; unsigned int flag1:1; unsigned int rest:30; } Flags;
typedef struct { unsigned int flag0:1; unsigned int rest:31; int field_4; } Arg0202142c;
typedef struct { unsigned int *pc; int timer; char pad[0x40]; unsigned *active[4]; unsigned *stack[4]; } State;
typedef struct Obj Obj;
typedef struct Context Context;
typedef struct { unsigned kind; union { State *state; Obj *obj; Context *context; } script; int unused; } Entry;
typedef struct { Flags flags; int active; unsigned int requests; int cb; int arg; int count; Entry entries[128]; } Group;
extern int func_0202142c(Arg0202142c *arg0);
extern int func_0202147c(int *p);
extern int func_020212cc(Group *p);
extern int func_02021c0c(void);
extern int func_02021cd8(State *s);
extern int func_020224c0(char *base, int mode, int val);
/* First parameter is the script state: func_02022430 only forwards it to
 * func_020224c0 as `char *base`. Its definition spells it `int a`, but
 * casting the pointer to int here does not match. */
extern int func_02022430(State *a, unsigned flags, int c, int b);
extern int func_0202359c(Obj *o);
extern int func_020240bc(Context *o);
extern int func_02024630(Obj *o);
extern int func_02027180(Obj *o);
extern int func_0202884c(Obj *o);
extern int func_0202a320(Obj *o);
typedef struct { int unknown; int index; char pad[0x2c]; Group groups[8]; } Manager;

int func_020216c8(Manager *base) {
    State *s;
    int j;
    Entry *e;
    unsigned *event;
    unsigned word;
    Group *g;
    int i;
    unsigned *old;
    int value;
    for (base->index = 0; base->index < 8; ++base->index) {
        g = &base->groups[base->index];
        if (g->active != 0 && g->flags.flag0 == 0) {
            i = 0;
            if (g->count > 0) {
                e = g->entries;
                do {
                    s = e->script.state;
                    if (g->flags.flag1) {
                        for (j = 0; j < 4; j++) {
                            event = s->active[j];
                            if (event != 0) {
                                word = event[0];
                                value = (short)func_020224c0((char *)s, (word >> 16) & 0xff, (unsigned short)event[1]);
                                if (func_02022430(s, (word >> 8) & 0xff, word & 0xff, value)) {
                                    s->pc = (unsigned int *)event[2];
                                    for (j = 0; j < 4; j++) s->active[j] = 0;
                                    s->timer = 0;
                                }
                            }
                        }
                    }
                    switch (e->kind) {
                    case 0:
                        old = s->pc;
                        while ((*s->pc >> 24) != 0xf0) {
                            if (func_02021cd8(s)) break;
                        }
                        if (s->pc != old) s->timer = 0;
                        else ++s->timer;
                        break;
                    case 1: func_0202359c(e->script.obj); break;
                    case 2: func_020240bc(e->script.context); break;
                    case 3: func_02024630(e->script.obj); break;
                    case 4: func_02027180(e->script.obj); break;
                    case 5: func_0202884c(e->script.obj); break;
                    case 6: func_0202a320(e->script.obj); break;
                    }
                    if (g->requests & 8) break;
                    ++i;
                    ++e;
                } while (i < g->count);
            }
            if (g->requests & 1) func_020212cc(g);
            else if (g->requests & 4) func_0202147c((int *)g);
            else if (g->requests & 2) func_0202142c((Arg0202142c *)g);
            g->requests = 0;
        }
    }
    func_02021c0c();
    return 1;
}
