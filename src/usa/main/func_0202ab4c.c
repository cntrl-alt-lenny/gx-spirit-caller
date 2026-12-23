/* func_0202ab4c: twin of func_0202ab10 but word @0xd8=0 and u16 @0xea
 * &= ~2 (bic). Then func_0202ab88(self), zero u16 @0xde/@0xe0,
 * func_0202ac98(self), return 1. */

extern void func_0202ab88(void *p);
extern void func_0202ac98(void *p);

typedef struct Obj0202aba0 {
    char            _pad_00[0xd8];
    int             f_d8;          /* +0xd8 (word) */
    char            _pad_dc[0xde - 0xdc];
    unsigned short  f_de;          /* +0xde */
    unsigned short  f_e0;          /* +0xe0 */
    char            _pad_e2[0xea - 0xe2];
    unsigned short  f_ea;          /* +0xea */
} Obj0202aba0;

int func_0202ab4c(Obj0202aba0 *self) {
    self->f_d8 = 0;
    self->f_ea &= ~2;
    func_0202ab88(self);
    self->f_de = 0;
    self->f_e0 = 0;
    func_0202ac98(self);
    return 1;
}
