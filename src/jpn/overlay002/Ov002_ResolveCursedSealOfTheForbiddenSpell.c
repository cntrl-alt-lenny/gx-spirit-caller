/* Ov002_ResolveCursedSealOfTheForbiddenSpell: global 3-way switch. switch+break to
 * a shared return 0; mwcc emits sequential cmp (no range-fusion). */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022ce1a8[];
extern void Ov002_AddPlayerEffect(int a, int f0, int five, int x);
extern int func_ov002_022100d4(struct S *, u16 *);
int Ov002_ResolveCursedSealOfTheForbiddenSpell(struct S *self, u16 *arg1) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        Ov002_AddPlayerEffect(1 - self->bit0, self->f0, 5, *arg1);
        return 0x7f;
    case 0x7f:
        func_ov002_022100d4(self, arg1);
        break;
    }
    return 0;
}
