#include "game/ov002_extra_cards.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateGravekeepersAssailant(void) {
    return Ov002_CountFaceUpCards(NECROVALLEY) != 0;
}
