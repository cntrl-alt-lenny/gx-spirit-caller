/* Ov002_CanActivateAmazonessArchers: The pool word is a function pointer. (family 86235) */

typedef unsigned short u16;

struct S02203db4 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Card_IsAmazoness(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
struct Ov002Effect;
extern int Ov002_CanActivateOnOpposingAttack(struct S02203db4 *effect, struct Ov002Effect *arg);

int Ov002_CanActivateAmazonessArchers(struct S02203db4 *self, struct Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->bit0, (void *)Card_IsAmazoness) == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg);
}
