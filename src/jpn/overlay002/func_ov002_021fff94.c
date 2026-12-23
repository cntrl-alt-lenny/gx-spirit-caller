/* func_ov002_021fff94: kind 2 asks func_ov002_021b3fb8 about this card's own
 * slot; every other kind defers to func_ov002_02203840. */
typedef unsigned short u16;

struct Ov002Self {
    u16 id;
    u16 side : 1;
    u16 index : 5;
    u16 kind : 6;
    u16 rest : 4;
};

extern int func_ov002_021b3fb8(int arg0, int arg1, int arg2);
/* The second argument is forwarded in r1, although the callee ignores it. */
extern int func_ov002_02203840(void *self, int arg1);

int func_ov002_021fff94(struct Ov002Self *self, int arg1) {
    if (self->kind == 2) {
        return func_ov002_021b3fb8(self->side, self->index, self->id);
    }
    return func_ov002_02203840(self, arg1);
}
