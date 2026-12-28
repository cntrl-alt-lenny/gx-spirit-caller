#include "game/ov002_effect.h"

/* Ov002_CanActivateWithThreeHarpiesOnce: C-39 — guard on helper1(bit0, &Card_IsHarpie) >= 3;
 * else tail helper2(self, arg). Pool word is a function pointer. */
typedef unsigned short u16;
extern int Card_IsHarpie(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int cardId));
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithThreeHarpiesOnce(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->player, Card_IsHarpie) < 3) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
