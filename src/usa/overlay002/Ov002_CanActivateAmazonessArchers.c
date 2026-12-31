#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

/* The opposing attack must find at least one face-up Amazoness on this side. */

typedef unsigned short u16;

extern int Card_IsAmazoness(int id);

int Ov002_CanActivateAmazonessArchers(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->player, Card_IsAmazoness) == 0) {
        return 0;
    }
    return Ov002_CanActivateOnOpposingAttack(self, arg);
}
