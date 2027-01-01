#include "game/ov002_effect.h"
#include "game/ov002_field_counts.h"

/* The other player needs a monster on the field. */
int Ov002_CanActivateSpiritsInvitation(Ov002Effect *effect) {
    return Ov002_CountMonsters(1 - effect->player) != 0;
}
