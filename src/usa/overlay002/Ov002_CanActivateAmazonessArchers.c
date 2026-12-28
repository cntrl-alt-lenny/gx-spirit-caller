#include "../game/ov002_effect.h"

/* Ov002_CanActivateAmazonessArchers: The pool word is a function pointer. (family 86235) */

typedef unsigned short u16;

extern int Card_IsAmazoness(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int cardId));
extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateAmazonessArchers(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->player, Card_IsAmazoness) == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg);
}
