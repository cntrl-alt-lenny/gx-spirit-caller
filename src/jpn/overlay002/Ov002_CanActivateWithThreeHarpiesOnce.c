#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;
extern int Card_IsHarpie(int id);
/* With at least three face-up Harpies, check once-per-turn use. */
int Ov002_CanActivateWithThreeHarpiesOnce(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->player, Card_IsHarpie) < 3) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(self, arg);
}
