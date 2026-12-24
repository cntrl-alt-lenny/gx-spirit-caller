/* Ov002_CanActivateAmazonessArchers: The pool word is a function pointer. (family 86235) */

typedef unsigned short u16;

struct S02203db4 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Card_IsAmazoness(int arg0);
extern int Ov002_CountFaceUpMonstersWhere(int bit, void *fn);
extern int func_ov002_022015cc(struct S02203db4 *self, int arg);

int Ov002_CanActivateAmazonessArchers(struct S02203db4 *self, int arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->bit0, (void *)Card_IsAmazoness) == 0) return 0;
    return func_ov002_022015cc(self, arg);
}
