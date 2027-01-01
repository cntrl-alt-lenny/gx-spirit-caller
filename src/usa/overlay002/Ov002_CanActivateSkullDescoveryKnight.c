#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateSkullDescoveryKnight(void) {
    return Ov002_CountActiveCards(MASK_OF_RESTRICT) == 0;
}
