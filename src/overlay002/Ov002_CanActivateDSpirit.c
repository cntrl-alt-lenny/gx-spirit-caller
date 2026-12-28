#include "game/ov002_effect.h"

/* Ov002_CanActivateDSpirit: C-39b tag-check skip + helper + tail-call.
 *
 *   if (self->event != 0x23) {
 *       if (helper1(bit0, TAG) != 0) return 0;
 *   }
 *   return helper2(self, arg1);
 */

extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern int Card_IsDestinyHero(int id);

int Ov002_CanActivateDSpirit(Ov002Effect *self, Ov002Effect *arg1) {
    if (self->event != 0x23) {
        if (Ov002_CountFaceUpMonstersWhere(self->player, Card_IsDestinyHero) != 0) return 0;
    }
    return Ov002_CanActivateSummonFromHandList(self, arg1);
}
