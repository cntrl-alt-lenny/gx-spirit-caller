typedef struct { int a; int b; } Pair;
typedef struct {
    char pad0[8]; int ctx; unsigned int flags;
    char pad1[0x30 - 0x10]; Pair rec;
} Self;
typedef struct {
    int field_0;
    int field_4, field_8, field_c, field_10;
    char _pad_14[4]; int field_18;
    int field_1c;
} Obj_t;
typedef struct {
    char pad0[0x30]; int state;
    char io[0x48]; Pair pair;
    int field84, field88, field8c;
} Manager;
extern Manager *data_021a5720;
extern int func_020893f8(Manager *self, int a, int b);
extern int func_02098068(Pair *out, const char *name);
extern int func_02097f94(Self *self, Pair p);
extern void func_02098294(Obj_t *obj);
void func_020895e4(Manager *self, const char *name, int a, int b) {
    self->field8c = 0;
    self->field84 = 0;
    self->field88 = 0;
    if (func_02098068(&self->pair, name) == 0) return;
    func_02098294((Obj_t *)self->io);
    if (func_02097f94((Self *)self->io, self->pair) == 0) return;
    self->state = 1;
    if (func_020893f8(self, a, b) != 0) data_021a5720 = self;
}
