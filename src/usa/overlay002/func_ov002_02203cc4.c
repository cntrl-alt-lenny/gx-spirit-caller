/* func_ov002_02203cc4: The pool word is a function pointer. (family 86235) */

typedef unsigned short u16;

struct S02203db4 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern void func_0202e748(void);
extern int func_ov002_021bbf20(int bit, void *fn);
extern int func_ov002_022015cc(struct S02203db4 *self, int arg);

int func_ov002_02203cc4(struct S02203db4 *self, int arg) {
    if (func_ov002_021bbf20(self->bit0, (void *)func_0202e748) == 0) return 0;
    return func_ov002_022015cc(self, arg);
}
