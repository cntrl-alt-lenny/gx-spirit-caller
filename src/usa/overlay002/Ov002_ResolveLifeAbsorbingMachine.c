/* Ov002_ResolveLifeAbsorbingMachine: The pool word is a FUNCTION pointer, not data. */

typedef unsigned short u16;

struct S02221af8 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int func_ov002_022219c8(void *self, void *arg1);
extern void *func_ov002_021b4204(int a, int b, void *fn, struct S02221af8 *self);

int Ov002_ResolveLifeAbsorbingMachine(struct S02221af8 *self) {
    func_ov002_021b4204(self->bit0, 0xb, (void *)func_ov002_022219c8, self);
    return 0;
}
