typedef struct Camera Camera;
typedef struct Obj Obj;
typedef struct Obj02025880 Obj02025880;
extern void func_0208e7a8(void);
extern int func_02024508(void);
extern int func_02023a14(Camera *p);
extern int func_02024280(Obj *o);
extern int func_02025624(Obj02025880 *o);
extern int func_020276e4(void *o);
extern int func_020291b0(Obj *o);
extern int func_0202a6c4(Obj *o);
extern int func_02028700(void);
extern int func_02021bd4(void);
typedef struct { unsigned kind; void *value; unsigned arg; } Entry;
typedef struct {
    unsigned disabled:1;
    unsigned rest:31;
    int active;
    char pad[12];
    int count;
    Entry entries[128];
} Record;
typedef struct { int unknown; int index; char pad[0x2c]; Record records[8]; } State;
int func_020218e0(State *s) {
    Record *r;
    int i;
    Entry *e;
    func_0208e7a8();
    func_02024508();
    for (s->index = 0; s->index < 8; s->index++) {
        r = &s->records[s->index];
        if (r->active != 0 && !r->disabled) {
            i = 0;
            if (r->count > 0) {
                e = r->entries;
                do {
                switch (e->kind) {
                case 1: func_02023a14(e->value); break;
                case 2: func_02024280(e->value); break;
                case 3: func_02025624(e->value); break;
                case 4: func_020276e4(e->value); break;
                case 5: func_020291b0(e->value); break;
                case 6: func_0202a6c4(e->value); break;
                }
                    i++;
                    e++;
                } while (i < r->count);
            }
        }
    }
    func_02028700();
    func_02021bd4();
    return 1;
}


