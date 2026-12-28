#include "game/ov002_effect.h"

/* Ov002_CanActivateOnceInAttackPosition: C-39f 2-D u16 table — if table[bit0][b1_5] != 0
 * return 0; else helper(self, arg). arg1 pass-through (gotcha 7). */
typedef unsigned short u16;
extern char gOv002_Duel_BattlePosition[];
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateOnceInAttackPosition(Ov002Effect *self, Ov002Effect *arg) {
    if (*(u16 *)(gOv002_Duel_BattlePosition + (self->player & 1) * 0x868 + self->slot * 0x14) != 0) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
